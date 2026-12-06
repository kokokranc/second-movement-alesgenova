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

#pragma once

/*
 * LCD MAPPING FACE
 *
 * Lights one raw COM/SEG output at a time. Press ALARM to advance; the active
 * COM/SEG pair is also printed to the USB serial console.
 */

#include "movement.h"

void lcd_mapping_face_setup(uint8_t watch_face_index, void ** context_ptr);
void lcd_mapping_face_activate(void *context);
bool lcd_mapping_face_loop(movement_event_t event, void *context);
void lcd_mapping_face_resign(void *context);

#define lcd_mapping_face ((const watch_face_t){ \
    lcd_mapping_face_setup, \
    lcd_mapping_face_activate, \
    lcd_mapping_face_loop, \
    lcd_mapping_face_resign, \
    NULL, \
})
