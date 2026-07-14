/*
 * mod_core_hid.c -- OreBolt OS hardware library module
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Core HID descriptor table shared by pauto and retro modules.
 *
 * GPIO register access goes through the FiiO M3K GPL kernel
 *       headers at $(KERNEL_HEADERS)/arch/mips/include/asm/mach-jz4760/.
 *       See HEADERS.md section 2.
 */
#include <stdint.h>
#include "panic_purge_api.h"
#include "log_manager.h"

int mod_core_hid_init(void) { LOG_INF("mod_core_hid init (stub)"); return 0; }
int mod_core_hid_deinit(void) { LOG_INF("mod_core_hid deinit (stub)"); return 0; }
