/*
 * panic_purge_api.h -- OreBolt OS hardware panic purge API
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * When HARDWARE_GPIO=1, mod_panic_hardware_purge.c drives the Ingenic X1000E
 * GPIO lines that physically cut power to the SD card slot and short the
 * SPI flash WP pin.  When HARDWARE_GPIO=0 (host dev), the same calls fall
 * through to safe stubs that only log.
 *
 * GPIO register definitions sourced from
 *       $(KERNEL_HEADERS)/arch/mips/include/asm/mach-jz4760/jz4760.h
 *       (the FiiO M3K GPL kernel tree).  See HEADERS.md §2.
 */
#ifndef PANIC_PURGE_API_H
#define PANIC_PURGE_API_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PURGE_TARGET_SD       = 1 << 0,
    PURGE_TARGET_SPI_FLASH= 1 << 1,
    PURGE_TARGET_NAND     = 1 << 2,
    PURGE_TARGET_RAM      = 1 << 3,
    PURGE_TARGET_ALL      = 0xFF
} purge_target_t;

/* Trigger a hardware purge.  Returns 0 on success, -errno on failure.
 * When HARDWARE_GPIO=0 this only logs and returns 0. */
int panic_purge_trigger(uint32_t targets);

/* Arm/disarm the panic-purge GPIO watchdog. */
int panic_purge_arm(uint32_t timeout_ms);
int panic_purge_disarm(void);

#ifdef __cplusplus
}
#endif
#endif /* PANIC_PURGE_API_H */
