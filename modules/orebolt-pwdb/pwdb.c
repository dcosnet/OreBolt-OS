/*
 * pwdb.c -- Password database (stub)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Password database + bcrypt/argon2 verify.
 *
 * Stub: placeholder screen with init/deinit surface.  main() runs the
 * LVGL loop until BACK is pressed.  Design-phase implementation
 * pending.
 */
#include "h2_ui.h"
#include "log_manager.h"

static lv_obj_t *pwdb_screen = NULL;

void pwdb_init(lv_obj_t *parent)
{
    pwdb_screen = lv_obj_create(parent);
    lv_obj_set_size(pwdb_screen, H2_LCD_WIDTH - 4, H2_LCD_HEIGHT - 4);
    lv_obj_center(pwdb_screen);

    lv_obj_t *lbl = lv_label_create(pwdb_screen);
    lv_label_set_text(lbl, "pwdb\n(stub)");
    lv_obj_center(lbl);

    LOG_INF("pwdb init");
}

void pwdb_deinit(void)
{
    if (pwdb_screen) {
        lv_obj_del(pwdb_screen);
        pwdb_screen = NULL;
    }
    LOG_INF("pwdb deinit");
}

int main(void)
{
    init_h2_graphics_runtime("PASSWORD DATABASE");
    pwdb_init(lv_scr_act());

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
    pwdb_deinit();
    return 0;
}
