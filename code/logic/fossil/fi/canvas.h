/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Canvas — 2D cell-based drawing primitives that give the library the
 * “appearance of 2D graphics” while remaining fully text/terminal based.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_CANVAS_H
#define FOSSIL_FI_CANVAS_H

#include "screen.h"
#include "style.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct fossil_fi_canvas {
    fossil_fi_screen_t *target;   /* usually a screen or window content */
    fossil_fi_style_t   default_style;
} fossil_fi_canvas_t;

/**
 * Bind a canvas to an existing screen (or window content screen).
 */
void fossil_fi_canvas_init(fossil_fi_canvas_t *canvas, fossil_fi_screen_t *target);

/**
 * Draw a single character / codepoint.
 */
void fossil_fi_canvas_put(fossil_fi_canvas_t *c, int x, int y,
                          uint32_t codepoint, const fossil_fi_style_t *style);

/**
 * Draw a horizontal or vertical line.
 */
void fossil_fi_canvas_hline(fossil_fi_canvas_t *c, int x, int y, int length,
                            uint32_t ch, const fossil_fi_style_t *style);
void fossil_fi_canvas_vline(fossil_fi_canvas_t *c, int x, int y, int length,
                            uint32_t ch, const fossil_fi_style_t *style);

/**
 * Draw a rectangle outline or filled.
 */
void fossil_fi_canvas_rect(fossil_fi_canvas_t *c, int x, int y, int w, int h,
                           uint32_t ch, const fossil_fi_style_t *style, bool filled);

/**
 * Draw text.
 */
void fossil_fi_canvas_text(fossil_fi_canvas_t *c, int x, int y,
                           const char *text, const fossil_fi_style_t *style);

/**
 * Simple “sprite” blit — copy a rectangular block of cells from a source
 * buffer (future extension point for more advanced 2D composition).
 */
void fossil_fi_canvas_blit(fossil_fi_canvas_t *c,
                           int dest_x, int dest_y,
                           const fossil_fi_cell_t *src,
                           int src_w, int src_h);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil {
namespace fi {

class Canvas {
public:
    explicit Canvas(Screen& screen) {
        fossil_fi_canvas_init(&canvas_, screen.handle());
    }
    explicit Canvas(fossil_fi_screen_t *target) {
        fossil_fi_canvas_init(&canvas_, target);
    }

    void put(int x, int y, uint32_t cp, const Style& style) {
        fossil_fi_canvas_put(&canvas_, x, y, cp, style.handle());
    }
    void hline(int x, int y, int len, uint32_t ch, const Style& style) {
        fossil_fi_canvas_hline(&canvas_, x, y, len, ch, style.handle());
    }
    void vline(int x, int y, int len, uint32_t ch, const Style& style) {
        fossil_fi_canvas_vline(&canvas_, x, y, len, ch, style.handle());
    }
    void rect(int x, int y, int w, int h, uint32_t ch, const Style& style, bool filled = false) {
        fossil_fi_canvas_rect(&canvas_, x, y, w, h, ch, style.handle(), filled);
    }
    void text(int x, int y, const char *str, const Style& style) {
        fossil_fi_canvas_text(&canvas_, x, y, str, style.handle());
    }

    fossil_fi_canvas_t* handle() { return &canvas_; }

private:
    fossil_fi_canvas_t canvas_{};
};

} /* namespace fi */
} /* namespace fossil */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_CANVAS_H */
