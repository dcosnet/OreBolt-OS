/*
 * h2_tick.h -- millisecond tick source for LVGL (LV_TICK_CUSTOM)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef H2_TICK_H
#define H2_TICK_H

#include <stdint.h>
#include <time.h>

static inline uint32_t h2_tick_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)(ts.tv_sec * 1000u + ts.tv_nsec / 1000000u);
}

#endif /* H2_TICK_H */
