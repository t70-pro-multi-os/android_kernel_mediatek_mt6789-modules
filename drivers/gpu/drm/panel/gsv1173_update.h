/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Firmware updater of the GSV1173 DSI-to-eDP bridge of the Teclast T70 Pro
 * panel, used by lcm_it6151_i2c.
 *
 * The bridge is reached at I2C address 0x58 through a DDC-like register
 * window: a write is {0xff, offset, data...}, a read sends {0xff, offset}
 * and reads the data back.
 */
#ifndef __GSV1173_UPDATE_H__
#define __GSV1173_UPDATE_H__

#include <linux/types.h>

#define IT6151_EDP_SLAVE_ADDR_WRITE	(0x58 << 0)
#define IT6151_MIPIRX_SLAVE_ADDR_WRITE	(0x6C << 0)

#define EDP_LOG(fmt, args...)	printk("[edp_bridge] " fmt, ##args)

typedef struct {
	u16 ChipNumber;
	u16 FWVersion;
	u16 reserved[2];
} UPDATE_INFO;

/* gsv1173_crc.c */
extern const u8 UpdConfigID[4];
extern const u8 UpdReplyID[4];
u8 calcCRC8(u8 *p, u32 len);

/* gsv1173_update.c */
int DDCWrite(u8 dev, u8 offset, u8 *buf, int count);
int DDCRead(u8 dev, u8 offset, u8 *buf, int count);
void get_edpic_info(UPDATE_INFO *info);
int appI2CUpdateInit(void);
int appI2CUpdateServer(u8 *data, u32 size, u32 addr);

/* lcm_it6151_edp.c */
int it6151_i2c_read_bytes(u8 dev_addr, u8 *read_buf, u8 *returnData, unsigned int size);
int it6151_i2c_write_bytes(u8 dev_addr, unsigned char *write_buf, unsigned int size);

#endif
