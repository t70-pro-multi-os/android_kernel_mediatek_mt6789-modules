# SPDX-License-Identifier: GPL-2.0
#
# Makefile for the Himax HX83132 touchscreen driver (hxchipset_i2c).
#
ccflags-y += -DCONFIG_TOUCHSCREEN_HIMAX_IC_HX83132
ccflags-y += -DCONFIG_TOUCHSCREEN_HIMAX_INSPECT
ccflags-y += -DCONFIG_TOUCHSCREEN_HIMAX_DEBUG
ccflags-y += -DCONFIG_DRM_MEDIATEK
ccflags-y += -I$(DEVICE_MODULES_PATH)/drivers/gpu/drm/mediatek/mediatek_v2

obj-$(CONFIG_TOUCHSCREEN_HIMAX_HX83132_I2C) += hxchipset_i2c.o
hxchipset_i2c-objs := himax_common.o himax_debug.o himax_firmware.o \
	himax_ic_HX83132.o himax_ic_core.o himax_inspection.o \
	himax_platform.o
