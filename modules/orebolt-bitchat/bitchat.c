/*
 * bitchat.c -- Mesh chat networking (stub)
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 *
 * Mesh chat networking (see src/modules/mod_bitchat_mesh.c).
 *
 * Stub: full module surface (init/deinit) so the build links cleanly.
 *            against liblvgl.so.  BLE mesh transport implementation pending.
 */
#include "h2_ui.h"
#include "log_manager.h"

static lv_obj_t *bitchat_screen = NULL;

void bitchat_init(lv_obj_t *parent)
{
    bitchat_screen = lv_obj_create(parent);
    lv_obj_set_size(bitchat_screen, H2_LCD_WIDTH - 4, H2_LCD_HEIGHT - 4);
    lv_obj_center(bitchat_screen);

    lv_obj_t *lbl = lv_label_create(bitchat_screen);
    lv_label_set_text(lbl, "bitchat\n(stub)");
    lv_obj_center(lbl);

    LOG_INF("bitchat init");
}

void bitchat_deinit(void)
{
    if (bitchat_screen) {
        lv_obj_del(bitchat_screen);
        bitchat_screen = NULL;
    }
    LOG_INF("bitchat deinit");
}
