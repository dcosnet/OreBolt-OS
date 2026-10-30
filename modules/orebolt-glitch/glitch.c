/*
 * glitch.c -- Hardware glitch injector (stub)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Hardware glitch injector (X1000E GPIO).
 *
 * Stub: placeholder screen with init/deinit surface.  main() runs the
 * LVGL loop until BACK is pressed.  Hardware-dependent implementation
 * pending.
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

int main(void)
{
    init_h2_graphics_runtime("GLITCH INJECTOR");
    glitch_init(lv_scr_act());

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
    glitch_deinit();
    return 0;
}
