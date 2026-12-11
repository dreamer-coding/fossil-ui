/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Simple layout helpers (box, horizontal/vertical stack, grid).
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_LAYOUT_H
#define FOSSIL_FI_LAYOUT_H

#include "widget.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FOSSIL_FI_LAYOUT_HORIZONTAL = 0,
    FOSSIL_FI_LAYOUT_VERTICAL,
    FOSSIL_FI_LAYOUT_GRID
} fossil_fi_layout_kind_t;

typedef struct fossil_fi_layout {
    fossil_fi_layout_kind_t kind;
    int                     x, y, width, height;
    int                     gap;
    int                     columns;   /* for grid */
    fossil_fi_widget_t    **children;
    int                     child_count;
    int                     child_capacity;
} fossil_fi_layout_t;

int32_t fossil_fi_layout_create(fossil_fi_layout_t *layout,
                                fossil_fi_layout_kind_t kind,
                                int x, int y, int width, int height);

void fossil_fi_layout_destroy(fossil_fi_layout_t *layout);

int32_t fossil_fi_layout_add(fossil_fi_layout_t *layout, fossil_fi_widget_t *child);

/**
 * Recompute child positions according to the layout rules.
 */
void fossil_fi_layout_reflow(fossil_fi_layout_t *layout);

/**
 * Draw all children.
 */
void fossil_fi_layout_draw(fossil_fi_layout_t *layout, fossil_fi_screen_t *screen);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil {
namespace fi {

class Layout {
public:
    Layout(fossil_fi_layout_kind_t kind, int x, int y, int w, int h) {
        fossil_fi_layout_create(&layout_, kind, x, y, w, h);
    }
    ~Layout() { fossil_fi_layout_destroy(&layout_); }

    Layout(const Layout&) = delete;
    Layout& operator=(const Layout&) = delete;

    int32_t add(fossil_fi_widget_t *child) {
        return fossil_fi_layout_add(&layout_, child);
    }
    void reflow() { fossil_fi_layout_reflow(&layout_); }
    void draw(Screen& screen) { fossil_fi_layout_draw(&layout_, screen.handle()); }

    fossil_fi_layout_t* handle() { return &layout_; }

private:
    fossil_fi_layout_t layout_{};
};

} /* namespace fi */
} /* namespace fossil */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_LAYOUT_H */
