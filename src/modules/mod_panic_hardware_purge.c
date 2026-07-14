/*
 * mod_panic_hardware_purge.c -- OreBolt OS hardware library module
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Hardware panic purge: cuts SD/SPI/NAND power via X1000E GPIO.
 *
 * GPIO register access goes through the FiiO M3K GPL kernel
 *       headers at $(KERNEL_HEADERS)/arch/mips/include/asm/mach-jz4760/.
 *       See HEADERS.md section 2.
 */
#include <stdint.h>
#include "panic_purge_api.h"
#include "log_manager.h"

int mod_panic_hardware_purge_init(void) { LOG_INF("mod_panic_hardware_purge init (stub)"); return 0; }
int mod_panic_hardware_purge_deinit(void) { LOG_INF("mod_panic_hardware_purge deinit (stub)"); return 0; }
