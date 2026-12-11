/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * screen.c — double-buffered screen surface
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/screen.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static fossil_fi_cell_t empty_cell(void)
{
    fossil_fi_cell_t c;
    c.codepoint = (uint32_t)' ';
    fossil_fi_style_reset(&c.style);
    return c;
}

int32_t fossil_fi_screen_create(fossil_fi_screen_t *screen,
                                fossil_fi_terminal_t *this_term)
{
    if (!screen || !this_term) return -1;
    memset(screen, 0, sizeof(*screen));
    screen->this_term = this_term;
    screen->rows = this_term->rows > 0 ? this_term->rows : 24;
    screen->cols = this_term->cols > 0 ? this_term->cols : 80;

    size_t cells = (size_t)screen->rows * (size_t)screen->cols;
    screen->front = (fossil_fi_cell_t *)calloc(cells, sizeof(fossil_fi_cell_t));
    screen->back  = (fossil_fi_cell_t *)calloc(cells, sizeof(fossil_fi_cell_t));
    if (!screen->front || !screen->back) {
        free(screen->front);
        free(screen->back);
        return -1;
    }
    fossil_fi_cell_t fill = empty_cell();
    for (size_t i = 0; i < cells; ++i) {
        screen->front[i] = fill;
        screen->back[i]  = fill;
    }
    screen->dirty = true;
    return 0;
}

void fossil_fi_screen_destroy(fossil_fi_screen_t *screen)
{
    if (!screen) return;
    free(screen->front);
    free(screen->back);
    screen->front = screen->back = NULL;
}

int32_t fossil_fi_screen_resize(fossil_fi_screen_t *screen)
{
    if (!screen || !screen->this_term) return -1;
    fossil_fi_terminal_query_size(screen->this_term);
    int new_rows = screen->this_term->rows;
    int new_cols = screen->this_term->cols;
    if (new_rows == screen->rows && new_cols == screen->cols)
        return 0;

    size_t cells = (size_t)new_rows * (size_t)new_cols;
    fossil_fi_cell_t *nf = (fossil_fi_cell_t *)calloc(cells, sizeof(fossil_fi_cell_t));
    fossil_fi_cell_t *nb = (fossil_fi_cell_t *)calloc(cells, sizeof(fossil_fi_cell_t));
    if (!nf || !nb) {
        free(nf); free(nb);
        return -1;
    }
    fossil_fi_cell_t fill = empty_cell();
    for (size_t i = 0; i < cells; ++i) {
        nf[i] = fill;
        nb[i] = fill;
    }
    free(screen->front);
    free(screen->back);
    screen->front = nf;
    screen->back  = nb;
    screen->rows  = new_rows;
    screen->cols  = new_cols;
    screen->dirty = true;
    return 0;
}

void fossil_fi_screen_clear(fossil_fi_screen_t *screen,
                            const fossil_fi_cell_t *fill)
{
    if (!screen || !screen->back) return;
    fossil_fi_cell_t c = fill ? *fill : empty_cell();
    size_t n = (size_t)screen->rows * (size_t)screen->cols;
    for (size_t i = 0; i < n; ++i)
        screen->back[i] = c;
    screen->dirty = true;
}

void fossil_fi_screen_put(fossil_fi_screen_t *screen,
                          int row, int col,
                          const fossil_fi_cell_t *cell)
{
    if (!screen || !cell) return;
    if (row < 0 || col < 0 || row >= screen->rows || col >= screen->cols)
        return;
    screen->back[row * screen->cols + col] = *cell;
    screen->dirty = true;
}

void fossil_fi_screen_puts(fossil_fi_screen_t *screen,
                           int row, int col,
                           const char *str,
                           const fossil_fi_style_t *style)
{
    if (!screen || !str) return;
    fossil_fi_style_t s;
    if (style) s = *style;
    else fossil_fi_style_reset(&s);

    int c = col;
    for (const char *p = str; *p && row < screen->rows; ++p) {
        if (*p == '\n') {
            row++;
            c = col;
            continue;
        }
        if (c >= screen->cols) break;
        fossil_fi_cell_t cell;
        cell.codepoint = (uint32_t)(unsigned char)*p;
        cell.style = s;
        fossil_fi_screen_put(screen, row, c, &cell);
        c++;
    }
}

int32_t fossil_fi_screen_refresh(fossil_fi_screen_t *screen)
{
    if (!screen || !screen->this_term || !screen->front || !screen->back)
        return -1;

    /* Naive full redraw for the skeleton; a real implementation diffs cells. */
    fossil_fi_terminal_move_cursor(screen->this_term, 1, 1);
    char ansi[64];
    fossil_fi_style_t last;
    fossil_fi_style_reset(&last);

    for (int r = 0; r < screen->rows; ++r) {
        for (int c = 0; c < screen->cols; ++c) {
            fossil_fi_cell_t *cell = &screen->back[r * screen->cols + c];
            if (memcmp(&cell->style, &last, sizeof(last)) != 0) {
                fossil_fi_style_to_ansi(&cell->style, ansi, sizeof(ansi));
                fossil_fi_terminal_puts(screen->this_term, ansi);
                last = cell->style;
            }
            char ch = (char)(cell->codepoint < 128 ? cell->codepoint : '?');
            fossil_fi_terminal_write(screen->this_term, &ch, 1);
            screen->front[r * screen->cols + c] = *cell;
        }
    }
    fossil_fi_terminal_puts(screen->this_term, "\x1b[0m");
    screen->dirty = false;
    return 0;
}
