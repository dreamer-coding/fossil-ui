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
 * Create a window. Content buffer is allocated to (width-2) x (height-2)
 * when border is true, otherwise width x height.
 */
int32_t fossil_fi_window_create(fossil_fi_window_t *win,
                                int x, int y, int width, int height,
                                const char *title, bool border);

void fossil_fi_window_destroy(fossil_fi_window_t *win);

/**
 * Move / resize the window.
 */
void fossil_fi_window_move(fossil_fi_window_t *win, int x, int y);
void fossil_fi_window_resize(fossil_fi_window_t *win, int width, int height);

/**
 * Draw the window (border + content) onto the given screen.
 */
void fossil_fi_window_draw(fossil_fi_window_t *win, fossil_fi_screen_t *screen);

/**
 * Get the content screen so callers can draw into the window.
 */
fossil_fi_screen_t *fossil_fi_window_content(fossil_fi_window_t *win);

#ifdef __cplusplus
} /* extern "C" */

#include <string>

namespace fossil {
namespace fi {

class Window {
public:
    Window(int x, int y, int w, int h, const std::string& title = "", bool border = true) {
        fossil_fi_window_create(&win_, x, y, w, h, title.c_str(), border);
    }
    ~Window() { fossil_fi_window_destroy(&win_); }

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    void move(int x, int y) { fossil_fi_window_move(&win_, x, y); }
    void resize(int w, int h) { fossil_fi_window_resize(&win_, w, h); }
    void draw(Screen& screen) { fossil_fi_window_draw(&win_, screen.handle()); }
    fossil_fi_screen_t* content() { return fossil_fi_window_content(&win_); }

    fossil_fi_window_t* handle() { return &win_; }

private:
    fossil_fi_window_t win_{};
};

} /* namespace fi */
} /* namespace fossil */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_WINDOW_H */
