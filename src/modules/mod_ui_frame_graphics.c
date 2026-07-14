/*
 * mod_ui_frame_graphics.c -- OreBolt OS hardware library module
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * LVGL frame graphics primitives (RGB565 blitters, double-buffer).
 *
 * GPIO register access goes through the FiiO M3K GPL kernel
 *       headers at $(KERNEL_HEADERS)/arch/mips/include/asm/mach-jz4760/.
 *       See HEADERS.md section 2.
 */
#include <stdint.h>
#include "panic_purge_api.h"
#include "log_manager.h"

int mod_ui_frame_graphics_init(void) { LOG_INF("mod_ui_frame_graphics init (stub)"); return 0; }
int mod_ui_frame_graphics_deinit(void) { LOG_INF("mod_ui_frame_graphics deinit (stub)"); return 0; }
