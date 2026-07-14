/*
 * glitch.c -- Hardware glitch injector (stub)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Hardware glitch injector (X1000E GPIO).
 *
 * Stub: full module surface (init/deinit) so the build links cleanly.
 *            against liblvgl.so.  Hardware-dependent implementation pending.
 */
#include "h2_ui.h"
#include "log_manager.h"

static lv_obj_t *glitch_screen = NULL;

void glitch_init(lv_obj_t *parent)
{
    glitch_screen = lv_obj_create(parent);
    lv_obj_set_size(glitch_screen, H2_LCD_WIDTH - 4, H2_LCD_HEIGHT - 4);
    lv_obj_center(glitch_screen);

    lv_obj_t *lbl = lv_label_create(glitch_screen);
    lv_label_set_text(lbl, "glitch\n(stub)");
    lv_obj_center(lbl);

    LOG_INF("glitch init");
}

void glitch_deinit(void)
{
    if (glitch_screen) {
        lv_obj_del(glitch_screen);
        glitch_screen = NULL;
    }
    LOG_INF("glitch deinit");
}
