/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * window.c — basic window / panel implementation
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/window.h"
#include <stdlib.h>
#include <string.h>

int32_t fossil_fi_window_create(fossil_fi_window_t *win,
                                int x, int y, int width, int height,
                                const char *title, bool border)
{
    if (!win || width < 3 || height < 3) return -1;
    memset(win, 0, sizeof(*win));
    win->x = x;
    win->y = y;
    win->width = width;
    win->height = height;
    win->border = border;
    win->visible = true;
    win->z = 0;
    fossil_fi_style_reset(&win->border_style);
    fossil_fi_style_reset(&win->title_style);
    win->title_style.attrs |= FOSSIL_FI_ATTR_BOLD;

    if (title) {
        size_t len = strlen(title) + 1;
        win->title = (char *)malloc(len);
        if (win->title) memcpy(win->title, title, len);
    }

    /* Content area is the inner region when bordered */
    int cw = border ? width - 2 : width;
    int ch = border ? height - 2 : height;
    if (cw < 1) cw = 1;
    if (ch < 1) ch = 1;

    win->content = (fossil_fi_screen_t *)calloc(1, sizeof(fossil_fi_screen_t));
    if (!win->content) {
        free(win->title);
        return -1;
    }
    win->content->rows = ch;
    win->content->cols = cw;
    size_t cells = (size_t)cw * (size_t)ch;
    win->content->front = (fossil_fi_cell_t *)calloc(cells, sizeof(fossil_fi_cell_t));
    win->content->back  = (fossil_fi_cell_t *)calloc(cells, sizeof(fossil_fi_cell_t));
    if (!win->content->front || !win->content->back) {
        free(win->content->front);
        free(win->content->back);
        free(win->content);
        free(win->title);
        return -1;
    }
    return 0;
}

void fossil_fi_window_destroy(fossil_fi_window_t *win)
{
    if (!win) return;
    free(win->title);
    if (win->content) {
        free(win->content->front);
        free(win->content->back);
        free(win->content);
    }
    memset(win, 0, sizeof(*win));
}

void fossil_fi_window_move(fossil_fi_window_t *win, int x, int y)
{
    if (!win) return;
    win->x = x;
    win->y = y;
}

void fossil_fi_window_resize(fossil_fi_window_t *win, int width, int height)
{
    if (!win || width < 3 || height < 3) return;
    /* For the skeleton we only update the outer size; content buffer
       resize can be added later. */
    win->width = width;
    win->height = height;
}

void fossil_fi_window_draw(fossil_fi_window_t *win, fossil_fi_screen_t *screen)
{
    if (!win || !screen || !win->visible) return;

    /* Simple box-drawing characters */
    const uint32_t tl = 0x250C, tr = 0x2510, bl = 0x2514, br = 0x2518;
    const uint32_t h  = 0x2500, v  = 0x2502;

    fossil_fi_cell_t cell;
    fossil_fi_style_reset(&cell.style);
    cell.style = win->border_style;

    if (win->border) {
        /* top / bottom */
        for (int i = 0; i < win->width; ++i) {
            cell.codepoint = h;
            fossil_fi_screen_put(screen, win->y, win->x + i, &cell);
            fossil_fi_screen_put(screen, win->y + win->height - 1, win->x + i, &cell);
        }
        /* sides */
        for (int i = 0; i < win->height; ++i) {
            cell.codepoint = v;
            fossil_fi_screen_put(screen, win->y + i, win->x, &cell);
            fossil_fi_screen_put(screen, win->y + i, win->x + win->width - 1, &cell);
        }
        /* corners */
        cell.codepoint = tl; fossil_fi_screen_put(screen, win->y, win->x, &cell);
        cell.codepoint = tr; fossil_fi_screen_put(screen, win->y, win->x + win->width - 1, &cell);
        cell.codepoint = bl; fossil_fi_screen_put(screen, win->y + win->height - 1, win->x, &cell);
        cell.codepoint = br; fossil_fi_screen_put(screen, win->y + win->height - 1, win->x + win->width - 1, &cell);

        /* title */
        if (win->title) {
            cell.style = win->title_style;
            int tx = win->x + 2;
            for (const char *p = win->title; *p && tx < win->x + win->width - 2; ++p, ++tx) {
                cell.codepoint = (uint32_t)(unsigned char)*p;
                fossil_fi_screen_put(screen, win->y, tx, &cell);
            }
        }
    }

    /* blit content */
    if (win->content) {
        int ox = win->border ? 1 : 0;
        int oy = win->border ? 1 : 0;
        for (int r = 0; r < win->content->rows; ++r) {
            for (int c = 0; c < win->content->cols; ++c) {
                fossil_fi_cell_t *src = &win->content->back[r * win->content->cols + c];
                fossil_fi_screen_put(screen, win->y + oy + r, win->x + ox + c, src);
            }
        }
    }
}

fossil_fi_screen_t *fossil_fi_window_content(fossil_fi_window_t *win)
{
    return win ? win->content : NULL;
}
