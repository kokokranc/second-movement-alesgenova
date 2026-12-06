/*
 * MIT License
 *
 * Copyright (c) 2026 Alessandro Genova
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <stdio.h>
#include "lcd_mapping_face.h"
#include "watch.h"

static uint8_t scan_index;
static uint8_t num_com;
static uint8_t num_seg;

static void lcd_mapping_face_show_output(void) {
    uint8_t com = scan_index / num_seg;
    uint8_t seg = scan_index % num_seg;

    watch_clear_display();
    watch_set_pixel(com, seg);
    printf("LCD mapping: COM=%u SEG=%u (ALARM advances)\r\n", com, seg);
}

void lcd_mapping_face_setup(uint8_t watch_face_index, void ** context_ptr) {
    (void) watch_face_index;
    (void) context_ptr;
}

void lcd_mapping_face_activate(void *context) {
    (void) context;

    scan_index = 0;
    num_com = 3;
    num_seg = 24;

    if (watch_get_lcd_type() == WATCH_LCD_TYPE_CUSTOM) {
        num_com = 4;
        num_seg = 23;
    }

    movement_request_tick_frequency(0);
    lcd_mapping_face_show_output();
}

bool lcd_mapping_face_loop(movement_event_t event, void *context) {
    (void) context;

    switch (event.event_type) {
        case EVENT_ALARM_BUTTON_UP:
            scan_index = (scan_index + 1) % (num_com * num_seg);
            lcd_mapping_face_show_output();
            break;
        case EVENT_TIMEOUT:
            movement_move_to_page(0);
            break;
        default:
            movement_default_loop_handler(event);
            break;
    }

    return true;
}

void lcd_mapping_face_resign(void *context) {
    (void) context;
    movement_request_tick_frequency(1);
    watch_clear_display();
}
