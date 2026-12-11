/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * High-level widgets (label, button, list, progress, menu, …).
 * These provide the “user-friendly modern curses-like” surface.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_WIDGET_H
#define FOSSIL_FI_WIDGET_H

#include "screen.h"
#include "style.h"
#include "event.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FOSSIL_FI_WIDGET_LABEL = 0,
    FOSSIL_FI_WIDGET_BUTTON,
    FOSSIL_FI_WIDGET_PROGRESS,
    FOSSIL_FI_WIDGET_LIST,
    FOSSIL_FI_WIDGET_INPUT,
    FOSSIL_FI_WIDGET_CHECKBOX,
    FOSSIL_FI_WIDGET_MENU
} fossil_fi_widget_type_t;

typedef struct fossil_fi_widget fossil_fi_widget_t;

struct fossil_fi_widget {
    fossil_fi_widget_type_t type;
    int                     x, y, width, height;
    bool                    focused;
    bool                    visible;
    bool                    enabled;
    fossil_fi_style_t       style;
    void                   *user_data;
    /* type-specific payload */
    union {
        struct { char *text; } label;
        struct { char *text; bool pressed; } button;
        struct { int value; int max; } progress;
        struct { char **items; int count; int selected; } list;
        struct { char *buffer; size_t capacity; size_t length; int cursor; } input;
        struct { char *text; bool checked; } checkbox;
        struct { char **items; int count; int selected; } menu;
    } data;
};

/**
 * Create a simple label widget.
 */
int32_t fossil_fi_widget_label_create(fossil_fi_widget_t *w,
                                      int x, int y, const char *text);

/**
 * Create a button.
 */
int32_t fossil_fi_widget_button_create(fossil_fi_widget_t *w,
                                       int x, int y, int width,
                                       const char *text);

/**
 * Create a progress bar (0..max).
 */
int32_t fossil_fi_widget_progress_create(fossil_fi_widget_t *w,
                                         int x, int y, int width,
                                         int max);

/**
 * Destroy widget and free any owned strings / arrays.
 */
void fossil_fi_widget_destroy(fossil_fi_widget_t *w);

/**
 * Draw the widget onto a screen (or window content screen).
 */
void fossil_fi_widget_draw(fossil_fi_widget_t *w, fossil_fi_screen_t *screen);

/**
 * Feed an event to the widget. Returns true if the event was consumed.
 */
bool fossil_fi_widget_handle_event(fossil_fi_widget_t *w,
                                   const fossil_fi_event_t *ev);

/**
 * Convenience: display a simple menu and return the selected index
 * (migration target for fossil_io_display_menu).
 */
int fossil_fi_widget_display_menu(const char *prompt,
                                  const char *choices[],
                                  int num_choices);

/**
 * Convenience: show a progress bar (migration target for fossil_io_show_progress).
 */
void fossil_fi_widget_show_progress(int progress);

#ifdef __cplusplus
} /* extern "C" */

#include <string>
#include <vector>

namespace fossil {
namespace fi {

class Widget {
public:
    static int32_t label(fossil_fi_widget_t& w, int x, int y, const std::string& text) {
        return fossil_fi_widget_label_create(&w, x, y, text.c_str());
    }
    static int32_t button(fossil_fi_widget_t& w, int x, int y, int width, const std::string& text) {
        return fossil_fi_widget_button_create(&w, x, y, width, text.c_str());
    }
    static int32_t progress(fossil_fi_widget_t& w, int x, int y, int width, int max) {
        return fossil_fi_widget_progress_create(&w, x, y, width, max);
    }
    static void destroy(fossil_fi_widget_t& w) { fossil_fi_widget_destroy(&w); }
    static void draw(fossil_fi_widget_t& w, Screen& screen) {
        fossil_fi_widget_draw(&w, screen.handle());
    }
    static bool handle_event(fossil_fi_widget_t& w, const fossil_fi_event_t& ev) {
        return fossil_fi_widget_handle_event(&w, &ev);
    }
    static int display_menu(const std::string& prompt,
                            const std::vector<std::string>& choices) {
        std::vector<const char*> ptrs;
        for (const auto& s : choices) ptrs.push_back(s.c_str());
        return fossil_fi_widget_display_menu(prompt.c_str(),
                                             ptrs.data(),
                                             static_cast<int>(ptrs.size()));
    }
    static void show_progress(int progress) {
        fossil_fi_widget_show_progress(progress);
    }
};

} /* namespace fi */
} /* namespace fossil */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_WIDGET_H */
