/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Low-level terminal abstraction. Handles raw mode, alternate screen buffer,
 * cursor visibility, terminal size queries, and basic ANSI output.
 * Designed to be the foundation that eventually absorbs the TUI helpers
 * currently present in fossil-io.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_TERMINAL_H
#define FOSSIL_FI_TERMINAL_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------
 * Terminal state
 * ------------------------------------------------------------ */

typedef struct fossil_fi_terminal {
    int     rows;
    int     cols;
    bool    raw_mode;
    bool    alt_screen;
    bool    cursor_visible;
    void   *platform;          /* opaque platform handle */
} fossil_fi_terminal_t;

/**
 * Initialise a terminal context. Queries size and prepares for TUI use.
 * @return 0 on success, negative on error.
 */
int32_t fossil_fi_terminal_init(fossil_fi_terminal_t *term);

/**
 * Restore terminal to original state and release resources.
 */
void fossil_fi_terminal_shutdown(fossil_fi_terminal_t *term);

/**
 * Enter or leave raw / cooked mode.
 */
int32_t fossil_fi_terminal_set_raw(fossil_fi_terminal_t *term, bool enable);

/**
 * Enter or leave the alternate screen buffer (full-screen TUIs).
 */
int32_t fossil_fi_terminal_set_alt_screen(fossil_fi_terminal_t *term, bool enable);

/**
 * Show or hide the cursor.
 */
void fossil_fi_terminal_set_cursor_visible(fossil_fi_terminal_t *term, bool visible);

/**
 * Move the hardware cursor to (row, col). 1-based like classic ANSI.
 */
void fossil_fi_terminal_move_cursor(fossil_fi_terminal_t *term, int row, int col);

/**
 * Query current terminal size. Updates term->rows / term->cols.
 * @return 0 or negative error.
 */
int32_t fossil_fi_terminal_query_size(fossil_fi_terminal_t *term);

/**
 * Write raw bytes to the terminal (escape sequences, etc.).
 */
int32_t fossil_fi_terminal_write(fossil_fi_terminal_t *term, const char *data, size_t len);

/**
 * Convenience: write a null-terminated string.
 */
int32_t fossil_fi_terminal_puts(fossil_fi_terminal_t *term, const char *str);

/**
 * Clear the visible screen (ANSI or platform equivalent).
 */
void fossil_fi_terminal_clear(fossil_fi_terminal_t *term);

#ifdef __cplusplus
} /* extern "C" */

#include <string>

namespace fossil {
namespace fi {

/**
 * C++ wrapper for the low-level terminal abstraction.
 */
class Terminal {
public:
    Terminal() { fossil_fi_terminal_init(&term_); }
    ~Terminal() { fossil_fi_terminal_shutdown(&term_); }

    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    int32_t set_raw(bool enable) { return fossil_fi_terminal_set_raw(&term_, enable); }
    int32_t set_alt_screen(bool enable) { return fossil_fi_terminal_set_alt_screen(&term_, enable); }
    void set_cursor_visible(bool visible) { fossil_fi_terminal_set_cursor_visible(&term_, visible); }
    void move_cursor(int row, int col) { fossil_fi_terminal_move_cursor(&term_, row, col); }
    int32_t query_size() { return fossil_fi_terminal_query_size(&term_); }
    int32_t write(const char *data, size_t len) { return fossil_fi_terminal_write(&term_, data, len); }
    int32_t puts(const char *str) { return fossil_fi_terminal_puts(&term_, str); }
    int32_t puts(const std::string& s) { return fossil_fi_terminal_puts(&term_, s.c_str()); }
    void clear() { fossil_fi_terminal_clear(&term_); }

    int rows() const { return term_.rows; }
    int cols() const { return term_.cols; }
    fossil_fi_terminal_t* handle() { return &term_; }
    const fossil_fi_terminal_t* handle() const { return &term_; }

private:
    fossil_fi_terminal_t term_{};
};

} /* namespace fi */
} /* namespace fossil */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_TERMINAL_H */
