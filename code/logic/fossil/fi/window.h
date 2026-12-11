/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Window / panel abstraction with borders, title, and z-order.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_WINDOW_H
#define FOSSIL_FI_WINDOW_H

#include "screen.h"
#include "style.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct fossil_fi_window {
    int               x, y;          /* top-left on screen (0-based) */
    int               width, height;
    char             *title;
    bool              border;
    bool              visible;
    int               z;             /* higher = on top */
    fossil_fi_style_t border_style;
    fossil_fi_style_t title_style;
    fossil_fi_screen_t *content;     /* private buffer for window content */
} fossil_fi_window_t;

/**
 * @brief Create a window and allocate its content buffer.
 * @param win Window structure to initialize.
 * @param x Top-left horizontal screen position.
 * @param y Top-left vertical screen position.
 * @param width Window width in cells.
 * @param height Window height in cells.
 * @param title Window title, or NULL for no title.
 * @param border Whether to draw a border; bordered content is width-2 by height-2.
 * @return 0 on success, or a nonzero error code.
 * @note The content buffer matches the interior dimensions when bordered.
 */
int32_t fossil_fi_window_create(fossil_fi_window_t *win,
                                int x, int y, int width, int height,
                                const char *title, bool border);

/**
 * @brief Release a window's owned resources.
 * @param win Window to destroy.
 * @return Nothing.
 * @note The window should have been initialized before destruction.
 */
void fossil_fi_window_destroy(fossil_fi_window_t *win);

/**
 * @brief Move the window to a new screen position.
 * @param win Window to move.
 * @param x New top-left horizontal screen position.
 * @param y New top-left vertical screen position.
 * @return Nothing.
 * @note The window dimensions are unchanged.
 */
void fossil_fi_window_move(fossil_fi_window_t *win, int x, int y);

/**
 * @brief Resize the window and its content buffer.
 * @param win Window to resize.
 * @param width New window width in cells.
 * @param height New window height in cells.
 * @return Nothing.
 * @note A bordered window's content excludes its border cells.
 */
void fossil_fi_window_resize(fossil_fi_window_t *win, int width, int height);

/**
 * @brief Draw the window, including its border and content, onto a screen.
 * @param win Window to draw.
 * @param screen Destination screen.
 * @return Nothing.
 * @note Drawing is clipped to the destination screen bounds.
 */
void fossil_fi_window_draw(fossil_fi_window_t *win, fossil_fi_screen_t *screen);

/**
 * @brief Get the window's content screen.
 * @param win Window whose content screen is requested.
 * @return The content screen, or NULL if unavailable.
 * @note Callers can draw directly into the returned screen.
 */
fossil_fi_screen_t *fossil_fi_window_content(fossil_fi_window_t *win);

#ifdef __cplusplus
} /* extern "C" */

#include <string>

namespace fossil::fi {

    class Window {
    public:
        /**
         * @brief Construct and initialize a window.
         * @param x Top-left horizontal screen position.
         * @param y Top-left vertical screen position.
         * @param w Window width in cells.
         * @param h Window height in cells.
         * @param title Window title, or an empty string for no title.
         * @param border Whether to draw a border around the window.
         * @return Nothing.
         * @note The window owns and manages its content screen buffer.
         */
        Window(int x, int y, int w, int h, const std::string& title = "", bool border = true) {
            fossil_fi_window_create(&win_, x, y, w, h, title.c_str(), border);
        }

        /**
         * @brief Destroy the window and release its owned resources.
         * @return Nothing.
         * @note The window content screen is released during destruction.
         */
        ~Window() { fossil_fi_window_destroy(&win_); }

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        /**
         * @brief Move the window to a new screen position.
         * @param x New top-left horizontal screen position.
         * @param y New top-left vertical screen position.
         * @return Nothing.
         * @note The window dimensions remain unchanged.
         */
        void move(int x, int y) { fossil_fi_window_move(&win_, x, y); }

        /**
         * @brief Resize the window and its content buffer.
         * @param w New window width in cells.
         * @param h New window height in cells.
         * @return Nothing.
         * @note A bordered window reserves border cells outside its content.
         */
        void resize(int w, int h) { fossil_fi_window_resize(&win_, w, h); }

        /**
         * @brief Draw the window onto a destination screen.
         * @param screen Destination screen.
         * @return Nothing.
         * @note Drawing includes the window border, title, and content.
         */
        void draw(Screen& screen) { fossil_fi_window_draw(&win_, screen.handle()); }

        /**
         * @brief Get the window's content screen.
         * @return The content screen, or NULL if unavailable.
         * @note Callers can draw directly into the returned screen.
         */
        fossil_fi_screen_t* content() { return fossil_fi_window_content(&win_); }

        /**
         * @brief Get the underlying C window structure.
         * @return A pointer to the window structure.
         * @note The returned pointer is owned by this Window object.
         */
        fossil_fi_window_t* handle() { return &win_; }

    private:
        fossil_fi_window_t win_{};
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_WINDOW_H */
