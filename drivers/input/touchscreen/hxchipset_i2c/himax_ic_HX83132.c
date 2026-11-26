// SPDX-License-Identifier: GPL-2.0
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

#include "himax_ic_HX83132.h"
#include "himax_modular.h"

/* register trace, enabled by debug_level bit 4 */
#define HX_REG_DBG	BIT(4)

static void hx83132_chip_init(void)
{
	hx_s_ts->chip_cell_type = CHIP_IS_IN_CELL;
	I("%s:IC cell type = %d\n", __func__, hx_s_ts->chip_cell_type);
	(hx_s_ic_data->checksum_type) = HX_TP_BIN_CHECKSUM_CRC;
	/*Himax: Set FW and CFG Flash Address*/
	(hx_s_fwbin->addr_fw_ver_maj) = 152581;  /*0x025405*/
	(hx_s_fwbin->addr_fw_ver_min) = 152582;  /*0x025406*/
	(hx_s_fwbin->addr_cfg_ver_maj) = 152832;  /*0x025500*/
	(hx_s_fwbin->addr_cfg_ver_min) = 152833;  /*0x025501*/
	(hx_s_fwbin->addr_cid_ver_maj) = 152578;  /*0x025402*/
	(hx_s_fwbin->addr_cid_ver_min) = 152579;  /*0x025403*/
	(hx_s_fwbin->addr_cfg_table) = 0x20000;
}

struct ic_setup_collect g_hx83132_setup = {

	._addr_psl = ADDR_PSL,
	._addr_cs_central_state = ADDR_CS_CENTRAL_STATE,

	._addr_system_reset = ADDR_SYSTEM_RESET,
	._addr_leave_safe_mode = ADDR_LEAVE_SAFE_MODE,
	._addr_ctrl_fw = ADDR_CTRL_FW,
	._addr_flag_reset_event = ADDR_FLAG_RESET_EVENT,
	._func_hsen = FUNC_HSEN,
	._func_smwp = FUNC_SMWP,
	._func_headphone = FUNC_HEADPHONE,
	._func_usb_detect = FUNC_USB_DETECT,
	._func_ap_notify_fw_sus     = FUNC_AP_NOTIFY_FW_SUS,
	._func_en  = FUNC_EN,
	._func_dis = FUNC_DIS,

	._addr_program_reload_from = ADDR_PROGRAM_RELOAD_FROM,
	._addr_program_reload_to = ADDR_PROGRAM_RELOAD_TO,
	._addr_program_reload_page_write = ADDR_PROGRAM_RELOAD_PAGE_WRITE,
	._addr_rawout_sel = HX83132_ADDR_RAWOUT_SEL,
	._addr_rawout_sel_2 = ADDR_RAWDATA_BUF,
	._addr_reload_status = ADDR_RELOAD_STATUS,
	._addr_reload_crc32_result = ADDR_RELOAD_CRC32_RESULT,
	._addr_reload_addr_from = ADDR_RELOAD_ADDR_FROM,
	._addr_reload_addr_cmd_beat = ADDR_RELOAD_ADDR_CMD_BEAT,
	._data_system_reset = DATA_SYSTEM_RESET,
	._data_leave_safe_mode = DATA_LEAVE_SAFE_MODE,
	._data_fw_stop = DATA_FW_STOP,
	._data_program_reload_start = DATA_PROGRAM_RELOAD_START, //useless
	._data_program_reload_compare = DATA_PROGRAM_RELOAD_COMPARE, //useless
	._data_program_reload_break = DATA_PROGRAM_RELOAD_BREAK, //useless

	._addr_set_frame = ADDR_SET_FRAME,
	._data_set_frame = DATA_SET_FRAME,

	._para_idle_dis = PARA_IDLE_DIS,
	._para_idle_en = PARA_IDLE_EN,
	._addr_sorting_mode_en      = ADDR_SORTING_MODE_EN,
	._addr_fw_mode_status       = ADDR_FW_MODE_STATUS,
	._addr_fw_ver               = ADDR_FW_VER,
	._addr_fw_cfg               = ADDR_FW_CFG,
	._addr_fw_vendor            = ADDR_FW_VENDOR,
	._addr_cus_info             = ADDR_CUS_INFO,
	._addr_proj_info            = ADDR_PROJ_INFO,
	._addr_fw_state             = ADDR_FW_STATE, //useless
	._addr_fw_dbg_msg           = ADDR_FW_DBG_MSG,

	._data_rawdata_ready_hb = DATA_RAWDATA_READY_HB,
	._data_rawdata_ready_lb = DATA_RAWDATA_READY_LB,
	._addr_ahb              = ADDR_AHB,
	._data_ahb_dis          = DATA_AHB_DIS,
	._data_ahb_en           = DATA_AHB_EN,
	._addr_event_stack      = ADDR_EVENT_STACK,

	._data_handshaking_end = DATA_HANDSHAKING_END,
#if defined(HX_ULTRA_LOW_POWER)
	._addr_ulpm_33 = ADDR_ULPM_33,
	._addr_ulpm_34 = ADDR_ULPM_34,
	._data_ulpm_11 = DATA_ULPM_11,
	._data_ulpm_22 = DATA_ULPM_22,
	._data_ulpm_33 = DATA_ULPM_33,
	._data_ulpm_aa = DATA_ULPM_AA,
#endif
	._addr_ctrl_mpap_ovl    = ADDR_CTRL_MPAP_OVL,
	._data_ctrl_mpap_ovl_on = DATA_CTRL_MPAP_OVL_ON,

	._addr_flash_spi200_trans_fmt = (ADDR_FLASH_CTRL_BASE + 0x10),
	._addr_flash_spi200_trans_ctrl = (ADDR_FLASH_CTRL_BASE + 0x20),
	._addr_flash_spi200_cmd = (ADDR_FLASH_CTRL_BASE + 0x24),
	._addr_flash_spi200_addr = (ADDR_FLASH_CTRL_BASE + 0x28),
	._addr_flash_spi200_data = (ADDR_FLASH_CTRL_BASE + 0x2c),
	._addr_flash_spi200_flash_speed = (ADDR_FLASH_CTRL_BASE + 0x40),

	._data_flash_spi200_txfifo_rst   = DATA_FLASH_SPI200_TXFIFO_RST,
	._data_flash_spi200_rxfifo_rst   = DATA_FLASH_SPI200_RXFIFO_RST,
	._data_flash_spi200_trans_fmt    = DATA_FLASH_SPI200_TRANS_FMT,
	._data_flash_spi200_trans_ctrl_1 = DATA_FLASH_SPI200_TRANS_CTRL_1,
	._data_flash_spi200_trans_ctrl_2 = DATA_FLASH_SPI200_TRANS_CTRL_2,
	._data_flash_spi200_trans_ctrl_3 = DATA_FLASH_SPI200_TRANS_CTRL_3,
	._data_flash_spi200_trans_ctrl_4 = DATA_FLASH_SPI200_TRANS_CTRL_4,
	._data_flash_spi200_trans_ctrl_5 = DATA_FLASH_SPI200_TRANS_CTRL_5,
	._data_flash_spi200_trans_ctrl_6 = DATA_FLASH_SPI200_TRANS_CTRL_6,
	._data_flash_spi200_trans_ctrl_7 = DATA_FLASH_SPI200_TRANS_CTRL_7,

	._data_flash_spi200_cmd_1 = DATA_FLASH_SPI200_CMD_1,
	._data_flash_spi200_cmd_2 = DATA_FLASH_SPI200_CMD_2,
	._data_flash_spi200_cmd_3 = DATA_FLASH_SPI200_CMD_3,
	._data_flash_spi200_cmd_4 = DATA_FLASH_SPI200_CMD_4,
	._data_flash_spi200_cmd_5 = DATA_FLASH_SPI200_CMD_5,
	._data_flash_spi200_cmd_6 = DATA_FLASH_SPI200_CMD_6,
	._data_flash_spi200_cmd_7 = DATA_FLASH_SPI200_CMD_7,
	._data_flash_spi200_cmd_8 = DATA_FLASH_SPI200_CMD_8,

	._addr_flash_protect    = ADDR_FLASH_PROTECT,
	._addr_mkey             = ADDR_MKEY,
	._addr_rawdata_buf      = ADDR_RAWDATA_BUF,
	._data_rawdata_end      = DATA_RAWDATA_END,
	._pwd_get_rawdata_start = PWD_GET_RAWDATA_START,
	._pwd_get_rawdata_end   = PWD_GET_RAWDATA_END,

	._addr_chk_fw_reload    = ADDR_CHK_FW_RELOAD,
	._addr_chk_fw_reload2   = ADDR_CHK_FW_RELOAD2,
#if !defined(HX_ZERO_FLASH)
	._data_fw_reload_dis    = DATA_FW_RELOAD_DIS,
#else
	._data_fw_reload_dis = DATA_ZF_FW_RELOAD_DIS,
#endif
	._data_fw_reload_en     = DATA_FW_RELOAD_EN,
	._addr_chk_irq_edge     = ADDR_CHK_IRQ_EDGE,
	._addr_info_ic_num      = ADDR_INFO_IC_NUM,
	._addr_info_channel_num = ADDR_INFO_CHANNEL_NUM,
	._addr_info_max_pt      = ADDR_INFO_MAX_PT,
	._addr_info_def_stylus  = ADDR_INFO_DEF_STYLUS,
	._addr_info_stylus_ratio = ADDR_INFO_STYLUS_RATIO,


#if defined(HX_ZERO_FLASH)
	._addr_reload_to_active = ADDR_RELOAD_TO_ACTIVE,
	._data_reload_to_active = DATA_RELOAD_TO_ACTIVE,
	._ovl_addr_handshake  = OVL_ADDR_HANDSHAKE,
	._ovl_section_num     = OVL_SECTION_NUM,
	._ovl_gesture_request = OVL_GESTURE_REQUEST,
	._ovl_gesture_reply   = OVL_GESTURE_REPLY,
	._ovl_border_request  = OVL_BORDER_REQUEST,
	._ovl_border_reply    = OVL_BORDER_REPLY,
	._ovl_sorting_request = OVL_SORTING_REQUEST,
	._ovl_sorting_reply   = OVL_SORTING_REPLY,
	._ovl_fault           = OVL_FAULT,
	._ovl_alg_request     = OVL_ALG_REQUEST,
	._ovl_alg_reply       = OVL_ALG_REPLY,
	._ovl_alg_fault       = OVL_ALG_FAULT,
#endif
	/* for inspection */
	._addr_normal_noise_thx   = ADDR_NORMAL_NOISE_THX,
	._addr_lpwug_noise_thx    = ADDR_LPWUG_NOISE_THX,
	._addr_noise_scale        = ADDR_NOISE_SCALE,
	._addr_recal_thx          = ADDR_RECAL_THX,
	._addr_palm_num           = ADDR_PALM_NUM,
	._addr_weight_sup         = ADDR_WEIGHT_SUP,
	._addr_normal_weight_a    = ADDR_NORMAL_WEIGHT_A,
	._addr_lpwug_weight_a     = ADDR_LPWUG_WEIGHT_A,
	._addr_weight_b           = ADDR_WEIGHT_B,
	._addr_max_dc             = ADDR_MAX_DC,
	._addr_skip_frame         = ADDR_SKIP_FRAME,
	._addr_neg_noise_sup      = ADDR_NEG_NOISE_SUP,
	._data_neg_noise          = DATA_NEG_NOISE,

};


void hx83132_burst_enable(uint8_t auto_add_4_byte)
{
	uint8_t tmp_data[DATA_LEN_4];
	uint8_t tmp_addr[DATA_LEN_4];

	/*I("%s,Entering\n", __func__);*/
	hx_parse_assign_cmd(ADDR_AHB_CONTINOUS, tmp_addr, DATA_LEN_1);
	hx_parse_assign_cmd(PARA_AHB_CONTINOUS, tmp_data, DATA_LEN_1);


	if (himax_bus_write(tmp_addr[0], NUM_NULL, tmp_data, 1) < 0) {
		E("%s: bus access fail!\n", __func__);
		return;
	}

	hx_parse_assign_cmd(ADDR_AHB_INC4, tmp_addr, DATA_LEN_1);
	hx_parse_assign_cmd(PARA_AHB_INC4, tmp_data, DATA_LEN_1);
	tmp_data[0] = (tmp_data[0] | auto_add_4_byte);
	if (himax_bus_write(tmp_addr[0], NUM_NULL, tmp_data, 1) < 0) {
		E("%s: bus access fail!\n", __func__);
		return;
	}
}

int hx83132_register_write(uint32_t addr, uint8_t *val, uint32_t len)
{

	mutex_lock(&hx_s_ts->reg_lock);


	if (addr == ADDR_FLASH_SPI200_DATA)
		hx83132_burst_enable(0);
	else if (len > DATA_LEN_4)
		hx83132_burst_enable(1);
	else
		hx83132_burst_enable(0);

	if (himax_bus_write(ADDR_AHB_ADDRESS_BYTE_0, addr, val,
		len + DATA_LEN_4) < 0) {
		E("%s: xfer fail!\n", __func__);
		mutex_unlock(&hx_s_ts->reg_lock);
		return BUS_FAIL;
	}

	mutex_unlock(&hx_s_ts->reg_lock);

	return NO_ERR;
}

static int hx83132_register_read(uint32_t addr, uint8_t *buf, uint32_t len)
{
	int ret = -1;
	uint8_t tmp_data[DATA_LEN_4];


	mutex_lock(&hx_s_ts->reg_lock);

	if (addr == ADDR_FLASH_SPI200_DATA)
		hx83132_burst_enable(0);
	else if (len > DATA_LEN_4)
		hx83132_burst_enable(1);
	else
		hx83132_burst_enable(0);

	if (himax_bus_write(ADDR_AHB_ADDRESS_BYTE_0, addr, NULL, 4) < 0) {
		E("%s: bus access fail!\n", __func__);
		mutex_unlock(&hx_s_ts->reg_lock);
		return BUS_FAIL;
	}

	hx_parse_assign_cmd(PARA_AHB_ACCESS_DIRECTION_READ,
		tmp_data,
		DATA_LEN_1);
	ret = himax_bus_write(ADDR_AHB_ACCESS_DIRECTION,
		NUM_NULL,
		&tmp_data[0],
		DATA_LEN_1);
	if (ret < 0) {
		E("%s: bus access fail!\n", __func__);
		mutex_unlock(&hx_s_ts->reg_lock);
		return BUS_FAIL;
	}

	if (himax_bus_read(ADDR_AHB_RDATA_BYTE_0, buf, len) < 0) {
		E("%s: bus access fail!\n", __func__);
		mutex_unlock(&hx_s_ts->reg_lock);
		return BUS_FAIL;
	}

	mutex_unlock(&hx_s_ts->reg_lock);

	return NO_ERR;
}

void hx83132_system_reset(void)
{
	uint8_t tmp_data[DATA_LEN_4];

	hx_parse_assign_cmd(DATA_SYSTEM_RESET, tmp_data, DATA_LEN_4);
	hx83132_register_write(ADDR_SYSTEM_RESET,
		tmp_data, DATA_LEN_4);
}

static void himax_stop_FW_byHost_enable(void)
{
	uint8_t check_STOP_FW = 0x6A;
	uint8_t cMax = 50;
	uint8_t cnt = 0;
	uint8_t tmp_data[DATA_LEN_4] = { 0 };

	hx83132_register_read(ADDR_CS_CENTRAL_STATE, tmp_data, DATA_LEN_4);
	if (hx_s_ts->debug_log_level & HX_REG_DBG)
		I("%s: R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
			ADDR_CS_CENTRAL_STATE,
			tmp_data[3], tmp_data[2], tmp_data[1], tmp_data[0]);

	if (tmp_data[0] != 0x05U) {
		I("%s: FW inactive status!\n", __func__);
	} else {
		do {
			hx83132_register_read(ADDR_CTRL_FW, tmp_data,
				DATA_LEN_4);
			I("%s: Check *(0x9000005C) => 0x%02X\n", __func__,
				tmp_data[0]);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
					ADDR_CTRL_FW,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			if (tmp_data[0] == check_STOP_FW)
				I("%s: finished\n", __func__);
			tmp_data[3] = 0x00;
			tmp_data[2] = 0x00;
			tmp_data[1] = 0x00;
			tmp_data[0] = 0x5A;
			hx83132_register_write(ADDR_CTRL_FW, tmp_data,
				DATA_LEN_4);
			usleep_range(20000, 21000);
			cnt += 1U;
		} while (cnt <= cMax);

		if (tmp_data[0] != check_STOP_FW)
			W("%s: Fail!\n", __func__);
	}
}

static void himax_stop_FW_byHost_disable(void)
{
	uint8_t tmp_data[DATA_LEN_4] = { 0 };

	hx83132_register_read(ADDR_CS_CENTRAL_STATE, tmp_data, DATA_LEN_4);

	if (tmp_data[0] == 0x05U) {
		I("%s: FW active status!\n", __func__);
	} else {
		(void)memset(tmp_data, 0x00, sizeof(tmp_data));

		hx83132_register_write(ADDR_CTRL_FW, tmp_data, DATA_LEN_4);

		I("%s: finished!\n", __func__);
	}
}

static bool hx83132_wait_broadcast_line(void)
{
	uint8_t tmp_data[DATA_LEN_4] = { 0 };
	uint16_t timeout = 0;

	hx83132_burst_enable(1);
	/* Check Read Bus*/
	tmp_data[0] = 0x01;
	if (hx_s_ts->debug_log_level & HX_REG_DBG)
		I("%s: Write R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
			CASCADE_ML0_MISO_IN_DLY,
			tmp_data[3], tmp_data[2], tmp_data[1], tmp_data[0]);
	hx83132_register_write(CASCADE_ML0_MISO_IN_DLY, tmp_data, DATA_LEN_4);
	do {
		usleep_range(10000, 11000);
		hx83132_register_read(CASCADE_ML0_DEBUG_1, tmp_data,
			DATA_LEN_4);
		if (hx_s_ts->debug_log_level & HX_REG_DBG)
			I("%s: Read R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
				CASCADE_ML0_DEBUG_1,
				tmp_data[3], tmp_data[2],
				tmp_data[1], tmp_data[0]);
		if (tmp_data[0] == 0x00U)
			break;
		timeout += 1U;
	} while (timeout <= BROADCAST_TIMEOUT);

	/* Check Write Bus*/
	(void)memset(tmp_data, 0x00, sizeof(tmp_data));
	if (hx_s_ts->debug_log_level & HX_REG_DBG)
		I("%s: Write R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
			CASCADE_ML0_MISO_IN_DLY,
			tmp_data[3], tmp_data[2], tmp_data[1], tmp_data[0]);
	hx83132_register_write(CASCADE_ML0_MISO_IN_DLY, tmp_data, DATA_LEN_4);
	do {
		usleep_range(10000, 11000);
		hx83132_register_read(CASCADE_ML0_DEBUG_1, tmp_data,
			DATA_LEN_4);
		if (hx_s_ts->debug_log_level & HX_REG_DBG)
			I("%s: Read R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
				CASCADE_ML0_DEBUG_1,
				tmp_data[3], tmp_data[2],
				tmp_data[1], tmp_data[0]);
		if (tmp_data[0] == 0x00U)
			break;
		timeout += 1U;
	} while (timeout <= BROADCAST_TIMEOUT);

	if (timeout >= BROADCAST_TIMEOUT) {
		I("%s: fail\n", __func__);
		return false;
	}
	return true;
}

static void hx83132_slave_local_reg_broadcast_write(uint8_t host_id,
	uint8_t waddr, uint8_t *wdata, uint8_t wlen)
{
	uint8_t tmp_data[DATA_LEN_4] = { 0 };
	uint32_t tmp_addr_32 = 0;
	uint8_t i = 0;

	I("%s Enter\n", __func__);

	if (wlen > 4U) {
		I("%s:Not support burst mode\n", __func__);
	} else {

		himax_stop_FW_byHost_enable();

		if (hx83132_wait_broadcast_line() == false) {
			I("%s:Broadcast fail\n", __func__);
		} else {
			/* Set Host ID */
			tmp_data[0] = (host_id == 0x7EU) ?
				host_id : (host_id << 1U);
			hx83132_register_write(CASCADE_ML0_HOST_ID, tmp_data,
				DATA_LEN_4);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
					CASCADE_ML0_HOST_ID,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			/* Switch Mode*/
			hx83132_register_read(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
					CASCADE_ML0_HRES_MODE,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			tmp_data[1] |= 0x01U;
			tmp_data[0] |= 0x20U;
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: Mod R%08XH<- 0x%02x%02x%02x%02x\n",
					__func__, CASCADE_ML0_HRES_MODE,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			hx83132_register_write(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);

			/* Broadcast write local register*/
			do {
				(void)memset(tmp_data, 0x00, sizeof(tmp_data));
				tmp_addr_32 = 0xC00F0000U |
					((uint16_t) waddr << 8);
				tmp_data[0] = wdata[i];
				if (hx_s_ts->debug_log_level & HX_REG_DBG)
					I("%s: R%08XH<- 0x%02x%02x%02x%02x\n",
						__func__, tmp_addr_32,
						tmp_data[3], tmp_data[2],
						tmp_data[1], tmp_data[0]);
				hx83132_register_write(tmp_addr_32, tmp_data,
					DATA_LEN_4);
				waddr++;
				i++;
			} while (i < wlen);
			/* Switch Mode*/
			hx83132_register_read(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);
			tmp_data[1] &= 0x7EU;
			hx83132_register_write(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: Write R%08XH<- 0x%02x%02x%02x%02x\n",
					__func__, CASCADE_ML0_HRES_MODE,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);

			himax_stop_FW_byHost_disable();
		}
	}
}

static void hx83132_slave_AHB_reg_broadcast_read(uint8_t host_id,
	uint32_t raddr, uint8_t *rdata, uint8_t rlen)
{
	uint8_t tmp_data[DATA_LEN_4] = { 0 };
	uint32_t tmp_addr_32 = 0;
	uint8_t i = 0;

	I("%s Enter host_id = %d\n", __func__, host_id);

	if (rlen > MAX_I2C_TRANS_SZ) {
		E("%s: read len over %d!\n", __func__, MAX_I2C_TRANS_SZ);
	} else {
		himax_stop_FW_byHost_enable();

		if (hx83132_wait_broadcast_line() == false) {
			I("%s:Broadcast fail\n", __func__);
		} else {
			/* Set Host ID*/
			tmp_data[0] = (host_id == 0x7EU) ?
				host_id : (host_id << 1U);
			hx83132_register_write(CASCADE_ML0_HOST_ID, tmp_data,
				DATA_LEN_4);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
					CASCADE_ML0_HOST_ID,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			/* Switch Mode*/
			hx83132_register_read(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: R%08XH<- 0x%02x%02x%02x%02x\n", __func__,
					CASCADE_ML0_HRES_MODE,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			tmp_data[1] |= 0x80U;
			tmp_data[1] &= 0xFEU;
			tmp_data[0] |= 0x20U;
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: Mod R%08XH<- 0x%02x%02x%02x%02x\n",
					__func__, CASCADE_ML0_HRES_MODE,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			hx83132_register_write(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);

			tmp_data[3] = 0x00;
			tmp_data[2] = 0x00;
			tmp_data[1] = 0x00;
			tmp_data[0] = (uint8_t)((raddr & 0xFF000000U) >> 24);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: New addr 0x%02x%02x%02x%02x\n", __func__,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);
			if (hx_s_ts->spi == NULL)
				hx83132_register_write(CASCADE_ML0_I2C_BUS,
					tmp_data, DATA_LEN_4);
			else
				hx83132_register_write(CASCADE_ML0_SPI_BUS,
					tmp_data, DATA_LEN_4);
			/* Broadcast read AHB register*/
			for (i = 0; i < rlen; i += 4U) {
				tmp_addr_32 = 0xC0000000U |
					(raddr & 0x00FFFFFFU);
				if (hx_s_ts->debug_log_level & HX_REG_DBG)
					I("%s: Read New addr 0x%08X\n",
						__func__, tmp_addr_32);
				hx83132_register_read(tmp_addr_32, &rdata[i],
					DATA_LEN_4);
				raddr = raddr + 4U;
			}
			/* Switch Mode*/
			hx83132_register_read(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);
			tmp_data[1] &= 0x7EU;
			hx83132_register_write(CASCADE_ML0_HRES_MODE, tmp_data,
				DATA_LEN_4);
			if (hx_s_ts->debug_log_level & HX_REG_DBG)
				I("%s: end R%08XH<- 0x%02x%02x%02x%02x\n",
					__func__, CASCADE_ML0_HRES_MODE,
					tmp_data[3], tmp_data[2],
					tmp_data[1], tmp_data[0]);

			himax_stop_FW_byHost_disable();
		}
	}
}

static bool hx83132_sense_off(bool check_en)
{
	uint8_t cnt = 0;
	uint8_t tmp_data[DATA_LEN_4];
	uint8_t tmp_addr[DATA_LEN_4];
	bool ret = 0;
	uint8_t chip_id_sel = 1;
	uint8_t total_ic_num = 1;

	if (hx_s_ts->initialized == true)
		total_ic_num = hx_s_ic_data->tx_ic_num
			* hx_s_ic_data->rx_ic_num;

	do {
		if (cnt == 0
		|| (tmp_data[0] != 0xA5
		&& tmp_data[0] != 0x00
		&& tmp_data[0] != 0x87)) {
			hx_parse_assign_cmd(DATA_FW_STOP,
				tmp_data,
				DATA_LEN_4);
			hx83132_register_write(ADDR_CTRL_FW,
				tmp_data,
				DATA_LEN_4);
		}

		/* check fw status */
		hx83132_register_read(ADDR_CS_CENTRAL_STATE,
			tmp_data, DATA_LEN_4);

		if (tmp_data[0] != 0x05) {
			I("%s: Do not need wait FW, Status = 0x%02X!\n",
					__func__, tmp_data[0]);
			break;
		}
		usleep_range(10000, 10001);

		hx83132_register_read(ADDR_CTRL_FW, tmp_data, 4);
		I("%s: cnt = %d, data[0] = 0x%02X!\n", __func__,
			cnt, tmp_data[0]);
	} while (tmp_data[0] != 0x87 && (++cnt < 10) && check_en == true);

	cnt = 0;

	do {
		/**
		 * I2C_password[7:0] set Enter safe mode : 0x31 ==> 0x27
		 * I2C_password[15:8] set Enter safe mode :0x32 ==> 0x95
		 */
		tmp_data[0] = PARA_SENSE_OFF_0;
		tmp_data[1] = PARA_SENSE_OFF_1;
		hx_parse_assign_cmd(ADDR_SENSE_ON_OFF_0, tmp_addr, DATA_LEN_1);
		if (himax_bus_write(tmp_addr[0], NUM_NULL, tmp_data,
			2) < 0) {
			E("%s: bus access fail!\n", __func__);
			ret = false;
			goto END;
		}

		/**
		 * Check enter_save_mode
		 */
		hx83132_register_read(ADDR_CS_CENTRAL_STATE,
			tmp_data, DATA_LEN_4);
		I("%s: Check enter_save_mode data[0]=%X\n", __func__,
			tmp_data[0]);

		if (tmp_data[0] == 0x0C) {
			/**
			 * Let the slave ICs enter safe mode too
			 */
			tmp_data[0] = PARA_SENSE_OFF_0;
			tmp_data[1] = PARA_SENSE_OFF_1;
			hx83132_slave_local_reg_broadcast_write(0x7E,
				ADDR_SENSE_ON_OFF_0, tmp_data, 2);

			if (hx_s_ts->debug_log_level & HX_REG_DBG) {
				for (chip_id_sel = 1;
					chip_id_sel < total_ic_num;
					chip_id_sel++) {
					hx83132_slave_AHB_reg_broadcast_read(
						chip_id_sel,
						ADDR_CS_CENTRAL_STATE,
						tmp_data, DATA_LEN_4);
					I("Slave %d : 0x900000A8 = 0x%02X\n",
						chip_id_sel, tmp_data[0]);
					if (tmp_data[0] != 0x0CU)
						break;
				}
			}
			ret = true;
			goto END;
		}
		usleep_range(10000, 10001);
		hx83132_system_reset();
	} while (cnt++ < 5);

END:

	return ret;
}

static void hx83132_sense_on(uint8_t FlashMode)
{
	uint8_t tmp_data[DATA_LEN_4];
	uint8_t tmp_addr[DATA_LEN_4];

	I("Enter %s\n", __func__);
	hx_s_core_fp._interface_on();
	hx_parse_assign_cmd(DATA_CLEAR, tmp_data, DATA_LEN_4);
	hx_s_core_fp._register_write(ADDR_CTRL_FW, tmp_data, DATA_LEN_4);
	/*msleep(20);*/
	usleep_range(10000, 10001);
	if (!FlashMode) {
		hx_s_core_fp._ic_reset(0);
	} else {
		I("%s:OK and Read status from IC = %X,%X\n", __func__,
			tmp_data[0], tmp_data[1]);
		/* reset code*/
		tmp_data[0] = 0x00;
		hx_parse_assign_cmd(ADDR_SENSE_ON_OFF_0, tmp_addr, DATA_LEN_4);
		if (himax_bus_write(tmp_addr[0], NUM_NULL,
			tmp_data, 1) < 0) {
			E("%s: cmd=%x bus access fail!\n",
			__func__,
			tmp_addr[0]);
		}
	}
}

bool hx83132_read_event_stack(uint8_t *buf, uint32_t length)
{
	struct time_var t_start, t_end, t_delta;
	int len = length;
	int ret = 0;

	if (hx_s_ts->debug_log_level & BIT(2))
		time_func(&t_start);

	ret = himax_bus_read(hx_s_ic_setup._addr_event_stack, buf, length);
	if (ret < 0)
		E("%s: bus access fail!\n", __func__);

	if (hx_s_ts->debug_log_level & BIT(2)) {
		time_func(&t_end);
		t_delta.tv_nsec = (t_end.tv_sec * 1000000000 + t_end.tv_nsec)
			- (t_start.tv_sec * 1000000000 + t_start.tv_nsec);

		hx_s_ts->bus_speed = (len * 9 * 1000000
			/ (int)t_delta.tv_nsec) * 13 / 10;
	}

	return (ret < 0) ? false : true;
}

bool hx83132_bin_desc_get(unsigned char *fw, uint32_t max_sz)
{
	uint32_t addr_t = 0;
	unsigned char *fw_buf = NULL;
	bool keep_on_flag = false;
	bool g_bin_desc_flag = false;

	do {
		fw_buf = &fw[addr_t];

		/*Check bin is with description table or not*/
		if (!g_bin_desc_flag) {
			if (fw_buf[0x00] == 0x00 && fw_buf[0x01] == 0x00
			&& fw_buf[0x02] == 0x00 && fw_buf[0x03] == 0x00
			&& fw_buf[0x04] == 0x00 && fw_buf[0x05] == 0x00
			&& fw_buf[0x06] == 0x00 && fw_buf[0x07] == 0x00
			&& fw_buf[0x0E] == 0x56)
				g_bin_desc_flag = true;
		}
		if (!g_bin_desc_flag) {
			I("%s: fw_buf[0x00] = %2X, fw_buf[0x0E] = %2X\n",
			__func__, fw_buf[0x00], fw_buf[0x0E]);
			I("%s: No description table\n",	__func__);
			break;
		}

		/*Get related data*/
		keep_on_flag = hx_s_core_fp._bin_desc_data_get(addr_t, fw_buf);

		addr_t = addr_t + FW_PAGE_SZ;
	} while (max_sz > addr_t && keep_on_flag);

	return g_bin_desc_flag;
}

bool hx83132_get_DSRAM_data(uint8_t *info_data, bool DSRAM_Flag)
{
	unsigned int i;
	unsigned char tmp_data[DATA_LEN_4];
	unsigned char end_data[DATA_LEN_4];
	unsigned char rawout_sel[DATA_LEN_4];
	unsigned int max_bus_size = HX83132_BUS_R_DLEN;
	uint8_t x_num = hx_s_ic_data->rx_num;
	uint8_t y_num = hx_s_ic_data->tx_num;
	unsigned int total_size = (x_num * y_num + x_num + y_num) * 2 + 4;
	unsigned int data_size = (x_num * y_num + x_num + y_num) * 2;
	unsigned int remain_size;
	uint8_t retry = 0;
	unsigned int addr;
	uint8_t  *temp_info_data = NULL;
	uint32_t checksum;
	int fw_run_flag = -1;
	uint8_t ic_idx = 0;
	uint8_t j = 0;
	uint32_t offset_a = 0;
	uint32_t offset_b = 0;
	size_t k = 0;

	I("%s, panel RX/TX = %d/%d; one IC RX/TX = %d/%d\n", __func__,
		hx_s_ic_data->rx_ic_num * hx_s_ic_data->rx_num,
		hx_s_ic_data->tx_ic_num * hx_s_ic_data->tx_num,
		hx_s_ic_data->rx_num, hx_s_ic_data->tx_num);
	hx_s_core_fp._register_read(ADDR_INFO_IC_NUM, tmp_data, DATA_LEN_4);
	I("%s, Tx IC Num=%02X, Rx IC Num=%02X, TX Channel Num=%02X, RX Channel Num=%02X\n",
		__func__, tmp_data[3], tmp_data[2], tmp_data[1], tmp_data[0]);

	temp_info_data = kcalloc((total_size + 8), sizeof(uint8_t), GFP_KERNEL);
	if (temp_info_data == NULL) {
		E("%s, Failed to allocate memory\n", __func__);
		return false;
	}

	hx_s_core_fp._register_read(hx_s_ic_setup._addr_rawout_sel,
		rawout_sel, DATA_LEN_4);
	I("%s: Now diag = %d\n", __func__, rawout_sel[0]);

	for (ic_idx = 0; ic_idx < HX83132_IC_NUM; ic_idx++) {
		/* 1. select the IC whose raw data FW outputs */
		rawout_sel[2] = ic_idx;
		retry = 50;
		do {
			hx_s_core_fp._register_write(
				hx_s_ic_setup._addr_rawout_sel,
				rawout_sel, DATA_LEN_4);
			hx_s_core_fp._register_read(
				hx_s_ic_setup._addr_rawout_sel,
				tmp_data, DATA_LEN_4);
			I("%s: [%d]rawoutsel = %02X %02X %02X %02X\n", __func__,
				ic_idx, tmp_data[3], tmp_data[2], tmp_data[1],
				tmp_data[0]);
			if (rawout_sel[0] == tmp_data[0]
			&& rawout_sel[2] == tmp_data[2])
				break;
		} while (--retry);

		/* 2. Start DSRAM Rawdata and Wait Data Ready */
		hx_parse_assign_cmd(hx_s_ic_setup._pwd_get_rawdata_start,
				tmp_data, DATA_LEN_4);
		hx_parse_assign_cmd(hx_s_ic_setup._pwd_get_rawdata_end,
				end_data, DATA_LEN_4);
		fw_run_flag = hx_s_core_fp._write_read_reg(
				hx_s_ic_setup._addr_rawdata_buf,
				tmp_data,
				end_data[1],
				end_data[0]);

		if (fw_run_flag < 0) {
			E("%s: Data NOT ready => bypass\n", __func__);
			kfree(temp_info_data);
			return false;
		}

		/* 3. Read RawData */
		retry = 0;
		while (retry++ < 5) {
			remain_size = total_size;
			while (remain_size > 0) {

				i = total_size - remain_size;
				addr = hx_s_ic_setup._addr_rawdata_buf + i;


				if (remain_size >= max_bus_size) {
					hx_s_core_fp._register_read(addr,
						&temp_info_data[i],
						max_bus_size);
					remain_size -= max_bus_size;
				} else {
					hx_s_core_fp._register_read(addr,
						&temp_info_data[i],
						remain_size);
					remain_size = 0;
				}
			}

			/* 5. Data Checksum Check */
			/* 2 is meaning PASSWORD NOT included */
			checksum = 0;
			for (i = 2; i < total_size; i += 2)
				checksum += temp_info_data[i+1]<<8
					| temp_info_data[i];

			if (checksum % 0x10000 != 0) {

				E("%s: check_sum_cal fail=%08X\n", __func__,
					checksum);

			} else {
				/* mutual data of this IC */
				for (i = 0; i < y_num; i++) {
					for (j = 0; j < x_num * 2; j++) {
						offset_a = ((i
						* hx_s_ic_data->rx_ic_num
						+ ic_idx) * x_num * 2) + j;
						offset_b = 4 + i * x_num * 2
							+ j;
						if (offset_a < (x_num * y_num
							+ x_num + y_num) * 4
						&& offset_b < data_size) {
							info_data[offset_a] =
							temp_info_data[offset_b];
						} else {
							E("%s: offset_a %d or offset_b %d is out of range\n",
							__func__, offset_a,
							offset_b);
							break;
						}
					}
				}
				/* self data of this IC: RX part */
				offset_a = hx_s_ic_data->rx_num
					* (hx_s_ic_data->rx_ic_num
					* hx_s_ic_data->tx_num + ic_idx)
					* 2;
				for (k = 0; k < x_num; k++) {
					info_data[offset_a + k * 2] =
					temp_info_data[4 + x_num * y_num * 2
						+ k * 2];
					info_data[offset_a + k * 2 + 1] =
					temp_info_data[4 + x_num * y_num * 2
						+ k * 2 + 1];
				}
				/* self data: TX part, from the first IC */
				if (ic_idx == 0) {
					offset_a = (hx_s_ic_data->rx_num
						* hx_s_ic_data->rx_ic_num
						* hx_s_ic_data->tx_num
						+ hx_s_ic_data->rx_num
						* hx_s_ic_data->rx_ic_num) * 2;
					for (k = 0; k < y_num; k++) {
						info_data[offset_a + k * 2] =
						temp_info_data[(x_num * y_num
							+ x_num) * 2 + k * 2];
						info_data[offset_a + k * 2 + 1] =
						temp_info_data[(x_num * y_num
							+ x_num) * 2 + k * 2 + 1];
					}
				}
				break;
			}
		}

		/* 4. FW stop outputing */
		tmp_data[3] = temp_info_data[3];
		tmp_data[2] = temp_info_data[2];
		tmp_data[1] = 0x00;
		tmp_data[0] = 0x00;
		hx_s_core_fp._register_write(hx_s_ic_setup._addr_rawdata_buf,
			tmp_data, DATA_LEN_4);

		if (retry >= 5) {
			E("%s: get IC %d data failed\n", __func__, ic_idx);
			break;
		}
	}

	kfree(temp_info_data);
	if (retry >= 5)
		return false;
	else
		return true;

}

void hx83132_init(void)
{
	hx_s_core_fp._interface_on = himax_mcu_interface_on;
	hx_s_core_fp._wait_wip = himax_mcu_wait_wip;
	hx_s_core_fp._init_psl = himax_mcu_init_psl;
#if !defined(HX_ZERO_FLASH)
	hx_s_core_fp._resume_ic_action = himax_mcu_resume_ic_action;
#endif
	hx_s_core_fp._suspend_ic_action = himax_mcu_suspend_ic_action;
	hx_s_core_fp._power_on_init = himax_mcu_power_on_init;

	hx_s_core_fp._calc_crc_by_ap = himax_mcu_calc_crc_by_ap;
	hx_s_core_fp._calc_crc_by_hw = himax_mcu_calc_crc_by_hw;
	hx_s_core_fp._set_reload_cmd = himax_mcu_set_reload_cmd;
	hx_s_core_fp._program_reload = himax_mcu_program_reload;
#if defined(HX_ULTRA_LOW_POWER)
	hx_s_core_fp._ulpm_in = himax_mcu_ulpm_in;
	hx_s_core_fp._black_gest_ctrl = himax_mcu_black_gest_ctrl;
#endif
	hx_s_core_fp._set_SMWP_enable = himax_mcu_set_SMWP_enable;
	hx_s_core_fp._set_HSEN_enable = himax_mcu_set_HSEN_enable;
	hx_s_core_fp._set_headphone_en = himax_mcu_set_headphone_en;
	hx_s_core_fp._usb_detect_set = himax_mcu_usb_detect_set;
	hx_s_core_fp._diag_register_set = himax_mcu_diag_register_set;
	// hx_s_core_fp._chip_self_test = himax_mcu_chip_self_test;
	hx_s_core_fp._idle_mode = himax_mcu_idle_mode;
#if !defined(HX_ZERO_FLASH)
	hx_s_core_fp._reload_disable = himax_mcu_reload_disable;
#endif
	hx_s_core_fp._read_ic_trigger_type = himax_mcu_read_ic_trigger_type;
	hx_s_core_fp._read_i2c_status = himax_mcu_read_i2c_status;
	hx_s_core_fp._read_FW_ver = himax_mcu_read_FW_ver;
	hx_s_core_fp._show_FW_ver = himax_mcu_show_FW_ver;
	hx_s_core_fp._read_event_stack = hx83132_read_event_stack;
	hx_s_core_fp._return_event_stack = himax_mcu_return_event_stack;
	hx_s_core_fp._calculateChecksum = himax_mcu_calculateChecksum;
	hx_s_core_fp._read_FW_status = himax_mcu_read_FW_status;
	hx_s_core_fp._irq_switch = himax_mcu_irq_switch;
	hx_s_core_fp._assign_sorting_mode = himax_mcu_assign_sorting_mode;

	hx_s_core_fp._ap_notify_fw_sus = hx_ap_notify_fw_sus;

	hx_s_core_fp._disable_flash_protected_mode =
			himax_mcu_disable_flash_protected_mode;
	hx_s_core_fp._chip_erase = himax_mcu_chip_erase;
	hx_s_core_fp._block_erase = himax_mcu_block_erase;
	hx_s_core_fp._sector_erase = himax_mcu_sector_erase;
	hx_s_core_fp._flash_programming = himax_mcu_flash_programming;
	hx_s_core_fp._flash_page_write = himax_mcu_flash_page_write;
	hx_s_core_fp._fts_ctpm_fw_upgrade_with_sys_fs =
			himax_mcu_fts_ctpm_fw_upgrade_with_sys_fs;
	hx_s_core_fp._flash_dump_func = himax_mcu_flash_dump_func;
	hx_s_core_fp._flash_lastdata_check = himax_mcu_flash_lastdata_check;
	hx_s_core_fp._bin_desc_data_get = hx_bin_desc_data_get;
	hx_s_core_fp._bin_desc_get = hx83132_bin_desc_get;
	hx_s_core_fp._diff_overlay_flash = hx_mcu_diff_overlay_flash;
	hx_s_core_fp._write_read_reg = himax_mcu_write_read_reg;
	hx_s_core_fp._get_DSRAM_data = hx83132_get_DSRAM_data;

	hx_s_core_fp._system_reset = hx83132_system_reset;
	hx_s_core_fp._leave_safe_mode = himax_mcu_leave_safe_mode;
	hx_s_core_fp._ic_reset = himax_mcu_ic_reset;
	hx_s_core_fp._tp_info_check = himax_mcu_tp_info_check;
	hx_s_core_fp._touch_information = himax_mcu_touch_information;
	hx_s_core_fp._calc_touch_data_size = himax_mcu_calcTouchDataSize;
	hx_s_core_fp._get_touch_data_size = himax_mcu_get_touch_data_size;
	hx_s_core_fp._hand_shaking = himax_mcu_hand_shaking;
	hx_s_core_fp._cal_data_len = himax_mcu_cal_data_len;
	hx_s_core_fp._diag_check_sum = himax_mcu_diag_check_sum;
	hx_s_core_fp._diag_parse_raw_data = himax_mcu_diag_parse_raw_data;
#if defined(HX_EXCP_RECOVERY)
	hx_s_core_fp._excp_hw_reset = himax_mcu_excp_hw_reset;
	hx_s_core_fp._excp_event_chk = himax_mcu_excp_event_chk;
	hx_s_core_fp._ic_excp_recovery = himax_mcu_ic_excp_recovery;
	hx_s_core_fp._excp_ic_reset = himax_mcu_excp_ic_reset;
#endif

	hx_s_core_fp._resend_cmd_func = himax_mcu_resend_cmd_func;

#if defined(HX_TP_PROC_GUEST_INFO)
	hx_s_core_fp.guest_info_get_status = himax_guest_info_get_status;
	hx_s_core_fp.read_guest_info = hx_read_guest_info;
#endif

#if defined(CONFIG_TOUCHSCREEN_HIMAX_INSPECT)
	hx_s_core_fp._turn_on_mp_func = hx_turn_on_mp_func;
	hx_s_core_fp._check_sorting_mode = himax_mcu_check_sorting_mode;
	hx_s_core_fp._get_noise_base = himax_get_noise_base;
	hx_s_core_fp._neg_noise_sup = himax_mcu_neg_noise_sup;
	hx_s_core_fp._get_noise_weight_test = himax_mcu_get_noise_weight_test;
	hx_s_core_fp._get_palm_num = himax_get_palm_num;
	hx_s_core_fp._switch_mode = himax_mcu_switch_mode_inspection;
	hx_s_core_fp._switch_data_type = himax_mcu_switch_data_type;
	hx_s_core_fp._check_mode = himax_mcu_check_mode;
	hx_s_core_fp._wait_sorting_mode = himax_mcu_wait_sorting_mode;
#endif
	hx_s_core_fp._suspend_proc = himax_suspend_proc;
	hx_s_core_fp._resume_proc = himax_resume_proc;

	hx_s_core_fp._burst_enable = hx83132_burst_enable;
	hx_s_core_fp._register_read = hx83132_register_read;
	hx_s_core_fp._register_write = hx83132_register_write;

	hx_s_core_fp._sense_off = hx83132_sense_off;
	hx_s_core_fp._sense_on = hx83132_sense_on;
	hx_s_core_fp._chip_init = hx83132_chip_init;
}

/* init end*/
/* CORE_INIT */


static bool hx83132_chip_detect(void)
{
	uint8_t tmp_data[DATA_LEN_4];
	bool ret = false;
	int i = 0;

	if (himax_bus_read(ADDR_AHB_CONTINOUS, tmp_data, 1) < 0) {
		E("%s: bus access fail!\n", __func__);
		return false;
	}

	if (hx83132_sense_off(false) == false) {
		ret = false;
		E("%s:_sense_off Fail:\n", __func__);
		return ret;
	}
	for (i = 0; i < 5; i++) {
		if (hx83132_register_read(HX83132_REG_ICID,
			tmp_data, DATA_LEN_4) != 0) {
			ret = false;
			E("%s:_register_read Fail:\n", __func__);
			return ret;
		}
		I("%s:Read driver IC ID = %X, %X, %X\n", __func__,
				tmp_data[3], tmp_data[2], tmp_data[1]);

		if ((tmp_data[3] == 0x83)
		&& (tmp_data[2] == 0x13)
		&& ((tmp_data[1] == 0x2a)
		|| (tmp_data[1] == 0x2b)
		|| (tmp_data[1] == 0x2c)
		|| (tmp_data[1] == 0x2d))) {
			snprintf(hx_s_ts->chip_name, 30, "%s%02X",
				HX_83132_SERIES_PWON, tmp_data[1]);
			(hx_s_ic_data)->ic_adc_num =
				HX83132_DATA_ADC_NUM;

			hx_s_ic_data->isram_num =
				HX83132_ISRAM_NUM;
			hx_s_ic_data->isram_sz =
				kzalloc(sizeof(uint32_t) *
				HX83132_ISRAM_NUM,
				GFP_KERNEL);
			hx_s_ic_data->isram_addr =
				kzalloc(sizeof(uint32_t) *
				HX83132_ISRAM_NUM,
				GFP_KERNEL);
			hx_s_ic_data->isram_sz[0] =
				HX83132_ISRAM_SZ;
			hx_s_ic_data->isram_addr[0] =
				HX83132_ISRAM_ADDR;

			hx_s_ic_data->dsram_num =
				HX83132_DSRAM_NUM;
			hx_s_ic_data->dsram_sz =
				kzalloc(sizeof(uint32_t) *
				HX83132_DSRAM_NUM,
				GFP_KERNEL);
			hx_s_ic_data->dsram_addr =
				kzalloc(sizeof(uint32_t) *
				HX83132_DSRAM_NUM,
				GFP_KERNEL);
			hx_s_ic_data->dsram_sz[0] =
				HX83132_DSRAM_SZ;
			hx_s_ic_data->dsram_addr[0] =
				HX83132_DSRAM_ADDR;

			hx_s_ic_data->flash_size = HX83132_FLASH_SIZE;

			hx_s_ic_data->dbg_reg_ary[0] = ADDR_FW_DBG_MSG;
			hx_s_ic_data->dbg_reg_ary[1] = ADDR_CHK_FW_STATUS;
			hx_s_ic_data->dbg_reg_ary[2] = ADDR_CHK_DD_STATUS;
			hx_s_ic_data->dbg_reg_ary[3] = ADDR_FLAG_RESET_EVENT;

			hx_s_ic_data->zero_event = 0;
			hx_s_ic_data->eb_event = 0;
			hx_s_ic_data->ec_event = 0;
			hx_s_ic_data->ed_event = 0;
			hx_s_ic_data->ee_event = 0;

			hx_s_ic_setup = g_hx83132_setup;
			hx83132_init();

			I("%s:IC name = %s\n", __func__,
				hx_s_ts->chip_name);

			I("Himax IC package %x%x%x in\n", tmp_data[3],
					tmp_data[2], tmp_data[1]);
			ret = true;
			goto FINAL;
		} else {
			ret = false;
			E("%s:Read driver ID register Fail:\n", __func__);
			E("Could NOT find Himax Chipset\n");
			E("Please check 1.VCCD,VCCA,VSP,VSN\n");
			E("2. LCM_RST,TP_RST\n");
			E("3. Power On Sequence\n");
		}
	}
FINAL:

	return ret;
}

bool _hx83132_init(void)
{
	bool ret = false;

	I("%s\n", __func__);
	ret = hx83132_chip_detect();
	return ret;
}
