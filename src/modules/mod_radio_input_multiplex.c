/*
 * mod_radio_input_multiplex.c -- OreBolt OS hardware library module
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Radio input multiplexer (BLE + LoRa + 433MHz) for radio-attached
 * input devices and future RF transports.
 *
 * GPIO register access goes through the FiiO M3K GPL kernel
 *       headers at $(KERNEL_HEADERS)/arch/mips/include/asm/mach-jz4760/.
 *       See HEADERS.md section 2.
 */
#include <stdint.h>
#include "panic_purge_api.h"
#include "log_manager.h"

int mod_radio_input_multiplex_init(void) { LOG_INF("mod_radio_input_multiplex init (stub)"); return 0; }
int mod_radio_input_multiplex_deinit(void) { LOG_INF("mod_radio_input_multiplex deinit (stub)"); return 0; }
