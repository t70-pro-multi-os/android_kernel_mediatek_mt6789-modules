// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 *
 * eDP bridge of the Teclast T70 Pro panel.
 *
 * The panel (panel-along_cyx_cv101wu_lh1038b) is fed over MIPI DSI to a
 * DSI-to-eDP bridge.  This driver binds the two I2C clients of the bridge
 * (it6151_mipirx and it6151_edp in the device tree) and gives the panel
 * code byte and block access to them (it6151_i2c_*).  On the T70 Pro the
 * bridge is a GSV1173 at address 0x58; 7 s after probe the driver checks
 * the firmware of the bridge against GSV1173_edp_fw.bin and updates it
 * when the chip matches and the version differs (gsv1173_update.c).
 *
 * sysfs: /sys/class/edp_firmware_upgrade/edp_firmware_upgrade
 *   read:  update status (1: updated, 2: failed) and the chip number and
 *          firmware version read from the bridge
 *   write: 1 runs the update again
 */
#include <linux/interrupt.h>
#include <linux/i2c.h>
#include <linux/slab.h>
#include <linux/irq.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/delay.h>
#include <linux/input.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/atomic.h>
#include <linux/vmalloc.h>
#include <linux/kobject.h>
#include <linux/jiffies.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/wait.h>
#include <linux/platform_device.h>
#include <linux/gpio.h>
#include <linux/pinctrl/consumer.h>
#include <linux/of_gpio.h>
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/mm_types.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/regulator/consumer.h>
#include <linux/clk.h>
#include <linux/workqueue.h>
#include <linux/firmware.h>
#include <linux/pm_wakeup.h>

#include "gsv1173_update.h"

#define IT6151_DRVNAME "IT6151"

#define EDP_FW_NAME		"GSV1173_edp_fw.bin"

/*
 * Driver data of the bridge client, allocated in probe and kept in
 * g_edp_data.  The layout is that of the stock driver; the fields marked
 * unused are not used by it either.  The update runs on its own ordered
 * workqueue and holds a wakeup source while it writes the flash.
 */
struct edp_chip_data {
	void *unused0[2];		/* not used by the stock driver */
	struct i2c_client *client;
	struct workqueue_struct *wq;
	struct delayed_work work;
	void *unused1[2];		/* not used by the stock driver */
	struct wakeup_source *ws;
	u8 status;			/* 1: updated, 2: update failed */
};

struct edp_chip_data *g_edp_data = NULL;

static struct i2c_client *it6151_mipirx;
static struct i2c_client *it6151_edp;

/*****************************************************************************
 * I2C access
 *
 * dev_addr selects the client: IT6151_MIPIRX_SLAVE_ADDR_WRITE (0x6c) is
 * it6151_mipirx, anything else it6151_edp (the GSV1173 at 0x58).
 *****************************************************************************/

/**
 * it6151_i2c_read_byte - read one register
 * @dev_addr: client address
 * @addr: register
 * @returnData: value read
 *
 * Return: 0 on success, -1 when the I2C transfer fails.
 */
int it6151_i2c_read_byte(u8 dev_addr, u8 addr, u8 *returnData)
{
	unsigned char pBuff = 0;
	unsigned char puSendCmd[1] = {addr};
	int ret, ret1;

	if (dev_addr == IT6151_MIPIRX_SLAVE_ADDR_WRITE) {
		ret = i2c_master_send(it6151_mipirx, puSendCmd, 1);
		ret1 = i2c_master_recv(it6151_mipirx, &pBuff, 1);
		if (ret < 0) {
			if (ret1 < 0)
				EDP_LOG("it6151_i2c_read_byte 6c - recv failed!!\n");
			EDP_LOG("it6151_i2c_read_byte 6c - addr=0x%x,send failed!!\n", addr);
			return -1;
		}
		if (ret1 < 0) {
			EDP_LOG("it6151_i2c_read_byte 6c - recv failed!!\n");
			return -1;
		}
	} else {
		if (i2c_master_send(it6151_edp, puSendCmd, 1) < 0) {
			EDP_LOG("it6151_i2c_read_byte - addr=0x%x,send failed!!\n", addr);
			return -1;
		}
		if (i2c_master_recv(it6151_edp, &pBuff, 1) < 0) {
			EDP_LOG("it6151_i2c_read_byte  - recv failed!!\n");
			return -1;
		}
	}
	*returnData = pBuff;
	return 0;
}
EXPORT_SYMBOL(it6151_i2c_read_byte);

/**
 * it6151_i2c_read_bytes - write a 2-byte command, then read
 * @dev_addr: client address (the transfer goes over the adapter of
 *            it6151_edp)
 * @read_buf: the 2 command bytes
 * @returnData: buffer for the data read
 * @size: number of bytes to read
 *
 * The transfer is tried 5 times, 2 ms apart.
 *
 * Return: 0 on success, -1 when all tries fail.
 */
int it6151_i2c_read_bytes(u8 dev_addr, u8 *read_buf, u8 *returnData, unsigned int size)
{
	int ret, retry = 0;
	struct i2c_msg msg[2] = {
		{ .addr = dev_addr, .flags = 0, .len = 2, .buf = read_buf, },
		{ .addr = dev_addr, .flags = I2C_M_RD, .len = size, .buf = returnData, },
	};

	do {
		ret = i2c_transfer(it6151_edp->adapter, msg, 2);
		if (ret == 2)
			return 0;
		retry++;
		EDP_LOG("I2c read retry[%d]:0x%x,0x%x\n", retry, read_buf[0], read_buf[1]);
		usleep_range(2000, 2100);
	} while (retry < 5);
	EDP_LOG("I2c read failed :0x%x,0x%x\n", read_buf[0], read_buf[1]);
	return -1;
}
EXPORT_SYMBOL(it6151_i2c_read_bytes);

/**
 * it6151_i2c_receive_byte - read one byte without sending a register
 * @dev_addr: client address
 * @returnData: value read
 *
 * Return: 0 on success, -1 when the I2C transfer fails.
 */
int it6151_i2c_receive_byte(u8 dev_addr, u8 *returnData)
{
	unsigned char pBuff = 0;

	if (dev_addr == IT6151_MIPIRX_SLAVE_ADDR_WRITE) {
		if (i2c_master_recv(it6151_mipirx, &pBuff, 1) < 0)
			EDP_LOG("it6151_i2c_read_byte 6c - recv failed!!\n");
		if (i2c_master_recv(it6151_mipirx, &pBuff, 1) < 0) {
			EDP_LOG("it6151_i2c_read_byte 6c - recv failed!!\n");
			return -1;
		}
	} else {
		if (i2c_master_recv(it6151_edp, &pBuff, 1) < 0) {
			EDP_LOG("it6151_i2c_read_byte  - recv failed!!\n");
			return -1;
		}
	}
	*returnData = pBuff;
	return 0;
}
EXPORT_SYMBOL(it6151_i2c_receive_byte);

/**
 * it6151_i2c_write_byte - write one register
 * @dev_addr: client address (0x6c or 0x58)
 * @addr: register
 * @writeData: value
 *
 * Return: 1 on success or unknown client, -1 when the I2C transfer fails.
 */
int it6151_i2c_write_byte(u8 dev_addr, u8 addr, u8 writeData)
{
	unsigned char write_buf[2] = {addr, writeData};

	/* dump write_data for check */
	EDP_LOG("[KE/it6151_i2c_write] dev_addr = 0x%x, write_data[0x%x] = 0x%x \n",
		dev_addr, addr, writeData);
	if (dev_addr == IT6151_MIPIRX_SLAVE_ADDR_WRITE) {
		if (i2c_master_send(it6151_mipirx, write_buf, 2) < 0) {
			EDP_LOG("%s %d error \n", __func__, __LINE__);
			return -1;
		}
	} else if (dev_addr == IT6151_EDP_SLAVE_ADDR_WRITE) {
		if (i2c_master_send(it6151_edp, write_buf, 2) < 0) {
			EDP_LOG("%s %d error \n", __func__, __LINE__);
			return -1;
		}
	} else {
		EDP_LOG("it6151_i2c_write_byte i2c_transfer error\n");
		return 1;
	}

	return 1;
}
EXPORT_SYMBOL(it6151_i2c_write_byte);

/* write size bytes (register first) to dev_addr;
 * the GSV1173 gets 5 tries, 2 ms apart */
int it6151_i2c_write_bytes(u8 dev_addr, unsigned char *write_buf, unsigned int size)
{
	int ret, retry;

	EDP_LOG("[KE/it6151_i2c_write] dev_addr = 0x%x, size=%d, write_data[1] = 0x%x write_data[2] = 0x%x\n",
		dev_addr, size, write_buf[1], write_buf[2]);
	if (dev_addr == IT6151_MIPIRX_SLAVE_ADDR_WRITE) {
		if (i2c_master_send(it6151_mipirx, write_buf, size) < 0) {
			EDP_LOG("%s %d error \n", __func__, __LINE__);
			return -1;
		}
	} else if (dev_addr == IT6151_EDP_SLAVE_ADDR_WRITE) {
		/* the bridge may not answer while it
		 * is busy: retry */
		for (retry = 0; retry < 5; retry++) {
			ret = i2c_master_send(it6151_edp, write_buf, size);
			if (ret >= 0)
				break;

			EDP_LOG("%s: i2c transfer retry=%d \n", __func__, retry);
			usleep_range(2000, 2100);
		}

		if (retry == 5) {
			EDP_LOG("%s %d error \n", __func__, __LINE__);
			return -1;
		}
	} else {
		EDP_LOG("it6151_i2c error address\n");
	}

	return 1;
}
EXPORT_SYMBOL(it6151_i2c_write_bytes);

/*****************************************************************************
 * Firmware update work, sysfs and driver
 *****************************************************************************/
/**
 * edp_firmware_upgrade_work - update the bridge firmware from
 * GSV1173_edp_fw.bin: 0x3f000 bytes at offset 0x40000 (bridge in partition
 * 0) or 0x1000 (partition 1) of the file
 * @work: the delayed work of the driver data
 */
void edp_firmware_upgrade_work(struct work_struct *work)
{
	struct edp_chip_data *chip = container_of(work, struct edp_chip_data, work.work);
	const struct firmware *fw = NULL;
	u8 *data;
	int partition, ret;
	u32 addr;

	EDP_LOG("Firmware upgrade work");
	if (chip->ws)
		__pm_stay_awake(chip->ws);
	chip->status = 0;

	ret = request_firmware(&fw, EDP_FW_NAME, &chip->client->dev);
	if (ret < 0) {
		EDP_LOG("<%s>Cannot get fw - %s (%d)\n", __func__, EDP_FW_NAME, ret);
		chip->status = 2;
		goto out;
	}
	if (!fw || !fw->data) {
		EDP_LOG("<%s>C fw - %s is invalid\n", __func__, EDP_FW_NAME);
		chip->status = 2;
		goto release;
	}
	data = (u8 *)fw->data;

	partition = appI2CUpdateInit();
	EDP_LOG("<%s>appI2CUpdateInit partition(%d)\n", __func__, partition);
	if (partition == 0) {
		addr = 0x40000;
	} else if (partition == 1) {
		addr = 0x1000;
	} else {
		EDP_LOG("<%s>appI2CUpdateInit failed partition(%d)\n", __func__, partition);
		chip->status = 2;
		goto release;
	}

	ret = appI2CUpdateServer(data + addr, 0x3f000, addr);
	if (ret < 0)
		chip->status = 2;
	else if (ret > 0)
		chip->status = 1;

release:
	release_firmware(fw);
out:
	if (chip->ws)
		__pm_relax(chip->ws);
}

static const struct i2c_device_id it6151_i2c_id[] = {
	{"it6151_mipirx", 1},
	{"it6151_edp", 1},
};

/*
 * match_id - log the client name and compare it with an id table entry.
 * Kept as a macro: in the stock driver this code is part of probe itself
 * (its log string is emitted before the allocation tags of probe).
 */
#define match_id(client, id) ({ \
	EDP_LOG("client_name=%s,id name=%s\n", (client)->name, (id)->name); \
	strcmp((client)->name, (id)->name) == 0; })

/* status of the last update and the version read from the bridge */
static ssize_t edp_firmware_upgrade_show(const struct class *class,
		const struct class_attribute *attr, char *buf)
{
	UPDATE_INFO info = {0};

	get_edpic_info(&info);
	return snprintf(buf, PAGE_SIZE,
		"edp firmware upgrade status:%d\n ICChipNumber=0x%x,ICFWVersion=0x%x\n",
		g_edp_data->status, info.ChipNumber, info.FWVersion);
}

/* writing 1 runs the update again */
static ssize_t edp_firmware_upgrade_store(const struct class *class,
		const struct class_attribute *attr, const char *buf, size_t count)
{
	unsigned int val = 0;
	int ret;

	ret = kstrtouint(buf, 10, &val);
	if (ret)
		return ret;

	EDP_LOG("upgrade val=%d\n", val);
	if (val == 1)
		queue_delayed_work(g_edp_data->wq, &g_edp_data->work,
				   msecs_to_jiffies(100));
	return count;
}
static CLASS_ATTR_RW(edp_firmware_upgrade);

static struct attribute *edp_firmware_upgrade_class_attrs[] = {
	&class_attr_edp_firmware_upgrade.attr,
	NULL,
};
ATTRIBUTE_GROUPS(edp_firmware_upgrade_class);

static struct class edp_firmware_upgrade_class = {
	.name = "edp_firmware_upgrade",
	.class_groups = edp_firmware_upgrade_class_groups,
};

static int IT6151_i2c_probe(struct i2c_client *client)
{
	struct edp_chip_data *chip;
	int err = 0;
	int ret;

	EDP_LOG("[it6151_i2c_driver_probe] start!\n");

	if (match_id(client, &it6151_i2c_id[0]))
	{
		if (!(it6151_mipirx = kmalloc(sizeof(struct i2c_client), GFP_KERNEL)))
		{
			err = -ENOMEM;
			goto exit;
		}

		memset(it6151_mipirx, 0, sizeof(struct i2c_client));

		it6151_mipirx = client;
	}
	else if (match_id(client, &it6151_i2c_id[1]))
	{
		if (!(it6151_edp = kmalloc(sizeof(struct i2c_client), GFP_KERNEL)))
		{
			err = -ENOMEM;
			goto exit;
		}

		memset(it6151_edp, 0, sizeof(struct i2c_client));

		it6151_edp = client;
	}
	else
	{
		EDP_LOG("[it6151_i2c_driver_probe] error!\n");

		err = -EIO;
		goto exit;
	}

	/* driver data and firmware update */
	chip = kzalloc(sizeof(*chip), GFP_KERNEL);
	if (!chip) {
		EDP_LOG("Allocate edp_chip_data failed");
		err = -ENOMEM;
		goto exit;
	}

	chip->client = client;
	chip->ws = wakeup_source_register(NULL, "edp_wakelock");
	if (!chip->ws)
		EDP_LOG("edp wakeup source request failed\n");

	chip->wq = create_singlethread_workqueue("edpupdate-workqueue");
	chip->status = 0;
	INIT_DELAYED_WORK(&chip->work, edp_firmware_upgrade_work);
	queue_delayed_work(chip->wq, &chip->work, msecs_to_jiffies(7000));

	ret = class_register(&edp_firmware_upgrade_class);
	if (ret < 0)
		EDP_LOG("%s: register edp_firmware_upgrade_class failed(%d)\n",
			__func__, ret);

	g_edp_data = chip;
	EDP_LOG("[it6151_i2c_driver_probe] %s i2c sucess!\n", client->name);

	return 0;

exit:
	return err;
}

static void IT6151_i2c_remove(struct i2c_client *client)
{
	if (g_edp_data) {
		if (g_edp_data->wq)
			destroy_workqueue(g_edp_data->wq);
		if (g_edp_data->ws)
			wakeup_source_unregister(g_edp_data->ws);
		kfree(g_edp_data);
	}
}

/*
 * As in the stock driver, neither this table nor it6151_i2c_id has a
 * terminating empty entry; the module keeps the stock data layout.
 */
static const struct of_device_id IT6151_of_match[] = {
	{.compatible = "mediatek,it6151_edp"},
	{.compatible = "mediatek,it6151_mipirx"},
};

static struct i2c_driver IT6151_i2c_driver = {
	.probe = IT6151_i2c_probe,
	.remove = IT6151_i2c_remove,
	.driver = {
		.name = IT6151_DRVNAME,
		.owner = THIS_MODULE,
		.of_match_table = IT6151_of_match,
	},
	.id_table = it6151_i2c_id,
};

int _IT6151_driver_init(void)
{
	int ret;

	EDP_LOG("IT6151_driver_init enter\n");
	ret = i2c_add_driver(&IT6151_i2c_driver);
	return ret;
}

void _IT6151_driver_exit(void)
{
	EDP_LOG("it6151exb_exit enter\n");
	i2c_del_driver(&IT6151_i2c_driver);
}

module_init(_IT6151_driver_init);
module_exit(_IT6151_driver_exit);

MODULE_DESCRIPTION("IT6151 Driver");
MODULE_AUTHOR("Along");
MODULE_LICENSE("GPL");
