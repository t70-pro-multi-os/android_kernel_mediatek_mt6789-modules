# SPDX-License-Identifier: GPL-2.0
#
# Awinic AW882xx smart PA (snd-soc-aw882xx)
#

ccflags-y += -I$(DEVICE_MODULES_PATH)/sound/soc/codecs/aw882xx

snd-soc-aw882xx-objs += aw882xx.o
snd-soc-aw882xx-objs += aw882xx_bin_parse.o
snd-soc-aw882xx-objs += aw882xx_calib.o
snd-soc-aw882xx-objs += aw882xx_device.o
snd-soc-aw882xx-objs += aw882xx_dsp.o
snd-soc-aw882xx-objs += aw882xx_init.o
snd-soc-aw882xx-objs += aw882xx_monitor.o
snd-soc-aw882xx-objs += aw882xx_spin.o

obj-$(CONFIG_SND_SOC_AW882XX) += snd-soc-aw882xx.o
