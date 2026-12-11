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
    fossil_fi_terminal_t *this_term;
    int                   rows;
    int                   cols;
    fossil_fi_cell_t     *front;   /* currently displayed */
    fossil_fi_cell_t     *back;    /* drawing target */
    bool                  dirty;
} fossil_fi_screen_t;

/**
 * @brief Create a screen attached to an initialized terminal.
 * @param screen Screen structure to initialize.
 * @param this_term Initialized terminal to attach to.
 * @return 0 on success; a negative value on failure.
 * @note Allocates front and back buffers sized to the current terminal.
 */
int32_t fossil_fi_screen_create(fossil_fi_screen_t *screen,
                                fossil_fi_terminal_t *this_term);

/**
 * @brief Destroy a screen and release its buffers.
 * @param screen Screen to destroy.
 * @return None.
 * @note Does not shut down the attached terminal.
 */
void fossil_fi_screen_destroy(fossil_fi_screen_t *screen);

/**
 * @brief Resize screen buffers to match the terminal size.
 * @param screen Screen to resize.
 * @return 0 on success; a negative value on failure.
 * @note Call after the terminal size changes, such as after SIGWINCH.
 */
int32_t fossil_fi_screen_resize(fossil_fi_screen_t *screen);

/**
 * @brief Clear the back buffer to the specified cell.
 * @param screen Screen whose back buffer is cleared.
 * @param fill Cell to use, or NULL for the default empty cell.
 * @return None.
 * @note The front buffer is unchanged until refresh.
 */
void fossil_fi_screen_clear(fossil_fi_screen_t *screen,
                            const fossil_fi_cell_t *fill);

/**
 * @brief Put a cell in the back buffer.
 * @param screen Screen whose back buffer is updated.
 * @param row Zero-based row position.
 * @param col Zero-based column position.
 * @param cell Cell to put at the specified position.
 * @return None.
 * @note Positions outside the screen bounds are ignored.
 */
void fossil_fi_screen_put(fossil_fi_screen_t *screen,
                          int row, int col,
                          const fossil_fi_cell_t *cell);

/**
 * @brief Write a string to the back buffer.
 * @param screen Screen whose back buffer is updated.
 * @param row Zero-based starting row.
 * @param col Zero-based starting column.
 * @param str UTF-8 or ASCII string to write.
 * @param style Style applied to the string.
 * @return None.
 * @note Writing stops when the string or screen bounds are reached.
 */
void fossil_fi_screen_puts(fossil_fi_screen_t *screen,
                           int row, int col,
                           const char *str,
                           const fossil_fi_style_t *style);

/**
 * @brief Present the back buffer on the terminal.
 * @param screen Screen to refresh.
 * @return 0 on success; a negative value on failure.
 * @note Emits only changed cells and updates the front buffer.
 */
int32_t fossil_fi_screen_refresh(fossil_fi_screen_t *screen);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil::fi {

    class Screen {
    public:
        /**
         * @brief Create a screen attached to the specified terminal.
         * @param this_term Terminal to attach to the screen.
         * @return None.
         * @note Screen creation allocates the front and back buffers.
         */
        explicit Screen(Terminal& this_term) {
            fossil_fi_screen_create(&screen_, this_term.handle());
        }

        /**
         * @brief Destroy the screen and release its buffers.
         * @param None.
         * @return None.
         * @note The destructor does not shut down the attached terminal.
         */
        ~Screen() { fossil_fi_screen_destroy(&screen_); }

        Screen(const Screen&) = delete;
        Screen& operator=(const Screen&) = delete;

        /**
         * @brief Resize the screen buffers to match the terminal size.
         * @param None.
         * @return 0 on success; a negative value on failure.
         * @note Call after the terminal size changes.
         */
        int32_t resize() { return fossil_fi_screen_resize(&screen_); }

        /**
         * @brief Clear the back buffer to the specified cell.
         * @param fill Cell used to fill the buffer, or nullptr for empty cells.
         * @return None.
         * @note The front buffer remains unchanged until refresh.
         */
        void clear(const fossil_fi_cell_t *fill = nullptr) {
            fossil_fi_screen_clear(&screen_, fill);
        }

        /**
         * @brief Put a cell in the back buffer.
         * @param row Zero-based row position.
         * @param col Zero-based column position.
         * @param cell Cell to place at the specified position.
         * @return None.
         * @note Positions outside the screen bounds are ignored.
         */
        void put(int row, int col, const fossil_fi_cell_t& cell) {
            fossil_fi_screen_put(&screen_, row, col, &cell);
        }

        /**
         * @brief Write a string to the back buffer.
         * @param row Zero-based starting row.
         * @param col Zero-based starting column.
         * @param str UTF-8 or ASCII string to write.
         * @param style Style applied to the string.
         * @return None.
         * @note Writing stops when the string or screen bounds are reached.
         */
        void puts(int row, int col, const char *str, const Style& style) {
            fossil_fi_screen_puts(&screen_, row, col, str, style.handle());
        }

        /**
         * @brief Present the back buffer on the terminal.
         * @param None.
         * @return 0 on success; a negative value on failure.
         * @note Emits only changed cells and updates the front buffer.
         */
        int32_t refresh() { return fossil_fi_screen_refresh(&screen_); }

        /**
         * @brief Get the current screen row count.
         * @param None.
         * @return Number of rows in the screen.
         * @note The value reflects the most recent successful resize.
         */
        int rows() const { return screen_.rows; }

        /**
         * @brief Get the current screen column count.
         * @param None.
         * @return Number of columns in the screen.
         * @note The value reflects the most recent successful resize.
         */
        int cols() const { return screen_.cols; }

        /**
         * @brief Get the underlying C screen structure.
         * @param None.
         * @return Pointer to the underlying screen structure.
         * @note The returned pointer remains owned by this Screen object.
         */
        fossil_fi_screen_t* handle() { return &screen_; }

    private:
        fossil_fi_screen_t screen_{};
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_SCREEN_H */
