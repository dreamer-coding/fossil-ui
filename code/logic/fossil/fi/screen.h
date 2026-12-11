/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Double-buffered screen surface. Provides the foundation for flicker-free
 * rendering and the “2D graphics” composition model.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_SCREEN_H
#define FOSSIL_FI_SCREEN_H

#include "terminal.h"
#include "style.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct fossil_fi_cell {
    uint32_t          codepoint;   /* Unicode code point (or ASCII) */
    fossil_fi_style_t style;
} fossil_fi_cell_t;

typedef struct fossil_fi_screen {
    fossil_fi_terminal_t *term;
    int                   rows;
    int                   cols;
    fossil_fi_cell_t     *front;   /* currently displayed */
    fossil_fi_cell_t     *back;    /* drawing target */
    bool                  dirty;
} fossil_fi_screen_t;

/**
 * Create a screen attached to an already-initialised terminal.
 * Allocates front/back buffers sized to the current terminal.
 */
int32_t fossil_fi_screen_create(fossil_fi_screen_t *screen,
                                fossil_fi_terminal_t *term);

/**
 * Destroy screen and free buffers. Does not shut down the terminal.
 */
void fossil_fi_screen_destroy(fossil_fi_screen_t *screen);

/**
 * Resize buffers to match current terminal size (call after SIGWINCH).
 */
int32_t fossil_fi_screen_resize(fossil_fi_screen_t *screen);

/**
 * Clear the back buffer to a given cell (or default empty cell).
 */
void fossil_fi_screen_clear(fossil_fi_screen_t *screen,
                            const fossil_fi_cell_t *fill);

/**
 * Put a single cell at (row, col) in the back buffer (0-based).
 */
void fossil_fi_screen_put(fossil_fi_screen_t *screen,
                          int row, int col,
                          const fossil_fi_cell_t *cell);

/**
 * Write a UTF-8 / ASCII string starting at (row, col) with the given style.
 */
void fossil_fi_screen_puts(fossil_fi_screen_t *screen,
                           int row, int col,
                           const char *str,
                           const fossil_fi_style_t *style);

/**
 * Composite back buffer onto front and emit only changed cells to the terminal.
 */
int32_t fossil_fi_screen_refresh(fossil_fi_screen_t *screen);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil {
namespace fi {

class Screen {
public:
    explicit Screen(Terminal& term) {
        fossil_fi_screen_create(&screen_, term.handle());
    }
    ~Screen() { fossil_fi_screen_destroy(&screen_); }

    Screen(const Screen&) = delete;
    Screen& operator=(const Screen&) = delete;

    int32_t resize() { return fossil_fi_screen_resize(&screen_); }
    void clear(const fossil_fi_cell_t *fill = nullptr) {
        fossil_fi_screen_clear(&screen_, fill);
    }
    void put(int row, int col, const fossil_fi_cell_t& cell) {
        fossil_fi_screen_put(&screen_, row, col, &cell);
    }
    void puts(int row, int col, const char *str, const Style& style) {
        fossil_fi_screen_puts(&screen_, row, col, str, style.handle());
    }
    int32_t refresh() { return fossil_fi_screen_refresh(&screen_); }

    int rows() const { return screen_.rows; }
    int cols() const { return screen_.cols; }
    fossil_fi_screen_t* handle() { return &screen_; }

private:
    fossil_fi_screen_t screen_{};
};

} /* namespace fi */
} /* namespace fossil */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_SCREEN_H */
