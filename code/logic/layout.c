/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * layout.c — simple box / stack / grid layout
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/layout.h"
#include <stdlib.h>
#include <string.h>

int32_t fossil_fi_layout_create(fossil_fi_layout_t *layout,
                                fossil_fi_layout_kind_t kind,
                                int x, int y, int width, int height)
{
    if (!layout) return -1;
    memset(layout, 0, sizeof(*layout));
    layout->kind = kind;
    layout->x = x;
    layout->y = y;
    layout->width = width;
    layout->height = height;
    layout->gap = 1;
    layout->columns = 1;
    layout->child_capacity = 8;
    layout->children = (fossil_fi_widget_t **)calloc(
        (size_t)layout->child_capacity, sizeof(fossil_fi_widget_t *));
    if (!layout->children) return -1;
    return 0;
}

void fossil_fi_layout_destroy(fossil_fi_layout_t *layout)
{
    if (!layout) return;
    free(layout->children);
    memset(layout, 0, sizeof(*layout));
}

int32_t fossil_fi_layout_add(fossil_fi_layout_t *layout, fossil_fi_widget_t *child)
{
    if (!layout || !child) return -1;
    if (layout->child_count >= layout->child_capacity) {
        int ncap = layout->child_capacity * 2;
        fossil_fi_widget_t **n = (fossil_fi_widget_t **)realloc(
            layout->children, (size_t)ncap * sizeof(fossil_fi_widget_t *));
        if (!n) return -1;
        layout->children = n;
        layout->child_capacity = ncap;
    }
    layout->children[layout->child_count++] = child;
    return 0;
}

void fossil_fi_layout_reflow(fossil_fi_layout_t *layout)
{
    if (!layout || layout->child_count == 0) return;

    if (layout->kind == FOSSIL_FI_LAYOUT_VERTICAL) {
        int cy = layout->y;
        for (int i = 0; i < layout->child_count; ++i) {
            fossil_fi_widget_t *w = layout->children[i];
            if (!w) continue;
            w->x = layout->x;
            w->y = cy;
            cy += w->height + layout->gap;
        }
    } else if (layout->kind == FOSSIL_FI_LAYOUT_HORIZONTAL) {
        int cx = layout->x;
        for (int i = 0; i < layout->child_count; ++i) {
            fossil_fi_widget_t *w = layout->children[i];
            if (!w) continue;
            w->x = cx;
            w->y = layout->y;
            cx += w->width + layout->gap;
        }
    } else { /* grid */
        int col = 0, row = 0;
        int cell_w = layout->columns > 0 ? layout->width / layout->columns : layout->width;
        for (int i = 0; i < layout->child_count; ++i) {
            fossil_fi_widget_t *w = layout->children[i];
            if (!w) continue;
            w->x = layout->x + col * cell_w;
            w->y = layout->y + row * (w->height + layout->gap);
            col++;
            if (col >= layout->columns) {
                col = 0;
                row++;
            }
        }
    }
}

void fossil_fi_layout_draw(fossil_fi_layout_t *layout, fossil_fi_screen_t *screen)
{
    if (!layout || !screen) return;
    for (int i = 0; i < layout->child_count; ++i) {
        if (layout->children[i])
            fossil_fi_widget_draw(layout->children[i], screen);
    }
}
