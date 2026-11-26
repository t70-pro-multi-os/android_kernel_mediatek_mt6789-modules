/* SPDX-License-Identifier: GPL-2.0 */
/*  Himax Android Driver Sample Code for HX83132 chipset
 *
 *  Copyright (C) 2024 Himax Corporation.
 *
 *  This software is licensed under the terms of the GNU General Public
 *  License version 2,  as published by the Free Software Foundation,  and
 *  may be copied,  distributed,  and modified under those terms.
 *
 *  This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 */

#ifndef H_HIMAX_IC_HX83132
#define H_HIMAX_IC_HX83132

#include "himax_platform.h"
#include "himax_common.h"
#include "himax_ic_core.h"
#include <linux/slab.h>
#if defined(CONFIG_TOUCHSCREEN_HIMAX_INSPECT)
#include "himax_inspection.h"
#endif

#define HX_83132_SERIES_PWON		"HX8313"

#define HX83132_DATA_ADC_NUM		3072

#define HX83132_ADDR_RAWOUT_SEL		0x100006ec

#define HX83132_REG_ICID		0x900000d0

#define HX83132_ISRAM_NUM		1
#define HX83132_ISRAM_SZ		0x24000
#define HX83132_ISRAM_ADDR		0x20000000

#define HX83132_DSRAM_NUM		1
#define HX83132_DSRAM_SZ		0x38000
#define HX83132_DSRAM_ADDR		0x10000000
#define HX83132_FLASH_SIZE		0x3fc00

/* raw data of each IC is read separately */
#define HX83132_IC_NUM			2
#define HX83132_BUS_R_DLEN		256

/* cascade (master/slave) link of the multi-IC HX83132 */
#define CASCADE_ML0_BASE_ADDR		0x80070000U
#define CASCADE_ML0_HRES_MODE		(CASCADE_ML0_BASE_ADDR + 0x004U)
#define CASCADE_ML0_DEBUG_1		(CASCADE_ML0_BASE_ADDR + 0x034U)
#define CASCADE_ML0_HOST_ID		(CASCADE_ML0_BASE_ADDR + 0x084U)
#define CASCADE_ML0_MISO_IN_DLY		(CASCADE_ML0_BASE_ADDR + 0x08CU)
#define CASCADE_ML0_I2C_BUS		(CASCADE_ML0_BASE_ADDR + 0x05CU)
#define CASCADE_ML0_SPI_BUS		(CASCADE_ML0_BASE_ADDR + 0x060U)
#define BROADCAST_TIMEOUT		100

#endif
