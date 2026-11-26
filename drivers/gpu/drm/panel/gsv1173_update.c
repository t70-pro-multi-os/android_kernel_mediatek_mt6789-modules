// SPDX-License-Identifier: GPL-2.0
/*
 * Firmware updater of the GSV1173 DSI-to-eDP bridge (Teclast T70 Pro).
 * There is no public source of it; this was rebuilt from the stock
 * lcm_it6151_i2c.ko.
 *
 * Update protocol:
 *  - appI2CUpdateInit() writes 0 to 0x2d and the config id to 0x22, then
 *    polls 0x27 for the reply id; its last byte tells the flash partition
 *    the bridge runs from (id + 0: partition 0, id + 1: partition 1);
 *  - appI2CUpdateServer() compares chip number and firmware version of the
 *    chip (0x3c, 0x3e) with the image (offsets 0x8c, 0x8e) and updates
 *    when the chip matches and the version differs: a 12-byte header
 *    {size, address, 0x11730001} goes to 0x30 with its CRC-8 to 0x2f,
 *    then 64-byte blocks go to 0x40 with their CRC-8 to 0x80.  Every step
 *    is a command written to 0x2c and acknowledged in 0x2b (the high
 *    nibble of the ack echoes the command).  A failed handshake restarts
 *    the transfer, up to 6 times; 0xaa to 0x22 leaves update mode.
 */
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/delay.h>

#include "gsv1173_update.h"

#define DDC_DEV			0xff
#define DDC_BUF_SIZE		64

static u8 RXDDCCmd;
static u32 RXDDCDataPoint;

int DDCWrite(u8 dev, u8 offset, u8 *buf, int count)
{
	u8 data[2 + DDC_BUF_SIZE] = {0};

	data[0] = dev;
	data[1] = offset;
	memcpy(&data[2], buf, count);
	EDP_LOG("<%s>: offset=0x%x,count=%d\n", __func__, offset, count);
	it6151_i2c_write_bytes(IT6151_EDP_SLAVE_ADDR_WRITE, data, count + 2);
	return 1;
}

int DDCRead(u8 dev, u8 offset, u8 *buf, int count)
{
	u8 data[2 + DDC_BUF_SIZE] = {0};

	data[0] = dev;
	data[1] = offset;
	EDP_LOG("<%s>: offset=0x%x,count=%d\n", __func__, offset, count);
	it6151_i2c_read_bytes(IT6151_EDP_SLAVE_ADDR_WRITE, data, buf, count);
	return 1;
}

void get_edpic_info(UPDATE_INFO *info)
{
	u8 buf[2] = {0};

	DDCRead(DDC_DEV, 0x3c, buf, 2);
	info->ChipNumber = (buf[0] << 8) | buf[1];
	DDCRead(DDC_DEV, 0x3e, buf, 2);
	info->FWVersion = (buf[0] << 8) | buf[1];
}

int appI2CUpdateInit(void)
{
	u8 buf[4];
	u8 i;

	RXDDCCmd = 0x00;
	DDCWrite(DDC_DEV, 0x2d, &RXDDCCmd, 1);
	memset(buf, 0, sizeof(buf));
	DDCWrite(DDC_DEV, 0x22, (u8 *)UpdConfigID, 4);
	for (i = 0; i < 100; i++) {
		mdelay(20);
		DDCRead(DDC_DEV, 0x27, buf, 4);
		if (buf[0] == UpdReplyID[0] && buf[1] == UpdReplyID[1] &&
		    buf[2] == UpdReplyID[2]) {
			if (buf[3] == UpdReplyID[3])
				return 0;
			if (buf[3] == UpdReplyID[3] + 1)
				return 1;
		}
	}
	return -1;
}

static void readMsgAck(u8 *ack)
{
	DDCRead(DDC_DEV, 0x2b, ack, 1);
	EDP_LOG("%s:msgack=%d\n", __func__, *ack);
}

static void writeMsgCmd(void)
{
	DDCWrite(DDC_DEV, 0x2c, &RXDDCCmd, 1);
}

static int msgCmdAndWaitNew(void)
{
	u8 ack;
	u16 i;

	writeMsgCmd();
	ack = 0;
	for (i = 0; i < 5000; i++) {
		mdelay(1);
		readMsgAck(&ack);
		if (ack && (ack & 0xf0) == (RXDDCCmd & 0xf0))
			break;
	}
	if (i >= 5000)
		return -1;
	RXDDCCmd += 0x10;
	return 0;
}

static int check_if_update(u8 *data)
{
	UPDATE_INFO info;
	u16 ChipNumber, FWVersion;

	get_edpic_info(&info);
	ChipNumber = (data[0x8c] << 8) | data[0x8d];
	FWVersion = (data[0x8e] << 8) | data[0x8f];
	EDP_LOG("<%s>: ICChipNumber=0x%x,ICFWVersion=0x%x,ChipNumber=0x%x,FWVersion==0x%x\n",
		__func__, info.ChipNumber, info.FWVersion, ChipNumber, FWVersion);
	if (info.ChipNumber == ChipNumber && info.FWVersion != FWVersion)
		return 1;
	return 0;
}

int appI2CUpdateServer(u8 *data, u32 size, u32 addr)
{
	u8 *p;
	u8 crc;
	int count;

	if (!check_if_update(data)) {
		EDP_LOG("%s:no need update\n", __func__);
		RXDDCCmd = 0xaa;
		DDCWrite(DDC_DEV, 0x22, &RXDDCCmd, 1);
		return 0;
	}

	count = 0;
retry:
	EDP_LOG("%s:count=%d\n", __func__, count);
	RXDDCDataPoint = 0;
	if (count == 6) {
		RXDDCCmd = 0xaa;
		DDCWrite(DDC_DEV, 0x22, &RXDDCCmd, 1);
		EDP_LOG("%s:failed count=%d\n", __func__, count);
		return -1;
	}
	size = (size + 0xff) & ~0xff;
	{
		/* update header: image size, flash address, chip id */
		u32 config[3] = {size, addr, 0x11730001};

		crc = calcCRC8((u8 *)config, sizeof(config));
		DDCWrite(DDC_DEV, 0x30, (u8 *)config, sizeof(config));
	}
	DDCWrite(DDC_DEV, 0x2f, &crc, 1);
	RXDDCCmd = 0x09;
	if (msgCmdAndWaitNew() < 0) {
		count++;
		goto retry;
	}
	while (RXDDCDataPoint < size) {
		EDP_LOG("%s write data offset=%d\n", __func__, RXDDCDataPoint);
		p = data + RXDDCDataPoint;
		crc = calcCRC8(p, DDC_BUF_SIZE);
		DDCWrite(DDC_DEV, 0x40, p, DDC_BUF_SIZE);
		DDCWrite(DDC_DEV, 0x80, &crc, 1);
		RXDDCDataPoint += DDC_BUF_SIZE;
		RXDDCCmd = (RXDDCCmd & 0xf0) | 0x06;
		if (msgCmdAndWaitNew() < 0) {
			count++;
			goto retry;
		}
	}
	RXDDCCmd = 0xaa;
	DDCWrite(DDC_DEV, 0x22, &RXDDCCmd, 1);
	DDCWrite(DDC_DEV, 0x2d, &RXDDCCmd, 1);
	EDP_LOG("%s update edp ic end\n", __func__);
	return 1;
}
