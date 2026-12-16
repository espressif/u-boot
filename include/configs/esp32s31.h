/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Board-specific U-Boot config header for ESP32-S31.
 *
 * Copyright (C) 2026, Espressif Systems (Shanghai) CO LTD
 */

#ifndef __ESP32S31_CONFIG_H
#define __ESP32S31_CONFIG_H

/*
 * SPL reads the FIT from the flash XIP window (mapped by the SPL
 * before load; see board/espressif/esp32s31/spl_flash.c).
 */
#define CFG_SYS_UBOOT_BASE     0x40000000

/*
 * Keep bootm and booti allocations in the first 16 MiB of PSRAM, which is
 * available on both supported board variants.
 */
#define CFG_EXTRA_ENV_SETTINGS \
	"bootm_low=0x50000000\0" \
	"bootm_size=0x1000000\0" \
	"kernel_addr=0x40400000\0" \
	"fdt_addr=0x40200000\0" \
	"bootargsnor=earlycon=sbi console=ttyS0 " \
		"root=mtd:rootfs rootfstype=jffs2 rw swiotlb=128\0" \
	"bootargsxip=earlycon=sbi console=ttyS0 " \
		"root=mtd:rootfs rootfstype=cramfs ro swiotlb=128\0" \
	"bootargssd=earlycon=sbi console=ttyS0 " \
		"root=/dev/mmcblk0p2 rootfstype=ext4 rootwait rw " \
		"swiotlb=128\0" \
	"fitboot=setenv bootargs_default ${bootargsnor}; " \
		"bootm ${kernel_addr}#conf-1\0" \
	"xipboot=setenv bootargs_default ${bootargsxip}; " \
		"booti ${kernel_addr} - ${fdt_addr}\0" \
	"norboot=if iminfo ${kernel_addr}; then run fitboot; " \
		"else run xipboot; fi\0"

#endif /* __ESP32S31_CONFIG_H */
