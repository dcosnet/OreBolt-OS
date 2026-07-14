/*
 * mod_forensics.c -- OreBolt OS hardware library module
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Forensic extraction engine -- dispatches .dd payloads by OS profile.
 *
 * GPIO register access goes through the FiiO M3K GPL kernel
 *       headers at $(KERNEL_HEADERS)/arch/mips/include/asm/mach-jz4760/.
 *       See HEADERS.md section 2.
 */
#include <stdint.h>
#include "panic_purge_api.h"
#include "log_manager.h"

int mod_forensics_init(void) { LOG_INF("mod_forensics init (stub)"); return 0; }
int mod_forensics_deinit(void) { LOG_INF("mod_forensics deinit (stub)"); return 0; }
