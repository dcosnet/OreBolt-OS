/*
 * rfid.c -- RFID/NFC reader module (stub)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * RFID/NFC reader module.
 *
 * Stub: placeholder screen with init/deinit surface.  main() runs the
 * LVGL loop until BACK is pressed.  Hardware-specific implementation
 * pending.
 */
#include "h2_ui.h"
#include "log_manager.h"

static lv_obj_t *rfid_screen = NULL;

void rfid_init(lv_obj_t *parent)
{
    rfid_screen = lv_obj_create(parent);
    lv_obj_set_size(rfid_screen, H2_LCD_WIDTH - 4, H2_LCD_HEIGHT - 4);
    lv_obj_center(rfid_screen);

    lv_obj_t *lbl = lv_label_create(rfid_screen);
    lv_label_set_text(lbl, "rfid\n(stub)");
    lv_obj_center(lbl);

    LOG_INF("rfid init");
}

void rfid_deinit(void)
{
    if (rfid_screen) {
        lv_obj_del(rfid_screen);
        rfid_screen = NULL;
    }
    LOG_INF("rfid deinit");
}

int main(void)
{
    init_h2_graphics_runtime("RFID READER");
    rfid_init(lv_scr_act());

    int input_fd = open("/dev/input/event0", O_RDONLY | O_NONBLOCK);
    struct input_event ev;

    for (;;) {
        lv_timer_handler();

        if (input_fd >= 0 &&
            read(input_fd, &ev, sizeof(struct input_event)) > 0) {
            if (ev.type == EV_KEY && ev.value == 1 &&
                ev.code == H2_KEY_BACK) {
                break;
            }
        }

        usleep(5000);
    }

    if (input_fd >= 0) close(input_fd);
    rfid_deinit();
    return 0;
}
