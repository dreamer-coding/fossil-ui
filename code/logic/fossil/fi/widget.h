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
 * @brief Create a simple label widget.
 * @param w Widget to initialize.
 * @param x Horizontal position of the label.
 * @param y Vertical position of the label.
 * @param text Null-terminated label text.
 * @return Status code indicating success or failure.
 * @note The widget copies or otherwise owns the label text as implemented by the library.
 */
int32_t fossil_fi_widget_label_create(fossil_fi_widget_t *w,
                                      int x, int y, const char *text);

/**
 * @brief Create a button widget.
 * @param w Widget to initialize.
 * @param x Horizontal position of the button.
 * @param y Vertical position of the button.
 * @param width Width of the button.
 * @param text Null-terminated button text.
 * @return Status code indicating success or failure.
 * @note The widget copies or otherwise owns the button text as implemented by the library.
 */
int32_t fossil_fi_widget_button_create(fossil_fi_widget_t *w,
                                       int x, int y, int width,
                                       const char *text);

/**
 * @brief Create a progress bar widget.
 * @param w Widget to initialize.
 * @param x Horizontal position of the progress bar.
 * @param y Vertical position of the progress bar.
 * @param width Width of the progress bar.
 * @param max Maximum progress value.
 * @return Status code indicating success or failure.
 * @note The progress value range is 0 through max.
 */
int32_t fossil_fi_widget_progress_create(fossil_fi_widget_t *w,
                                         int x, int y, int width,
                                         int max);

/**
 * @brief Destroy a widget and free its owned resources.
 * @param w Widget to destroy.
 * @return No return value.
 * @note This frees owned strings and arrays, and the caller must not use the widget afterward.
 */
void fossil_fi_widget_destroy(fossil_fi_widget_t *w);

/**
 * @brief Draw a widget onto a screen.
 * @param w Widget to draw.
 * @param screen Screen or window content screen to receive the widget.
 * @return No return value.
 * @note The widget is only drawn when it is configured for display.
 */
void fossil_fi_widget_draw(fossil_fi_widget_t *w, fossil_fi_screen_t *screen);

/**
 * @brief Feed an event to a widget.
 * @param w Widget that receives the event.
 * @param ev Event to process.
 * @return true if the event was consumed; false otherwise.
 * @note Event handling behavior depends on the widget type and state.
 */
bool fossil_fi_widget_handle_event(fossil_fi_widget_t *w,
                                   const fossil_fi_event_t *ev);

/**
 * @brief Display a simple menu and return the selected index.
 * @param prompt Prompt text shown before the choices.
 * @param choices Array of null-terminated choice strings.
 * @param num_choices Number of entries in the choices array.
 * @return The selected choice index, or an implementation-defined error or cancellation value.
 * @note This is the migration target for fossil_io_display_menu.
 */
int fossil_fi_widget_display_menu(const char *prompt,
                                  const char *choices[],
                                  int num_choices);

/**
 * @brief Show a progress bar.
 * @param progress Progress value to display.
 * @return No return value.
 * @note This is the migration target for fossil_io_show_progress.
 */
void fossil_fi_widget_show_progress(int progress);

#ifdef __cplusplus
} /* extern "C" */

#include <string>
#include <vector>

namespace fossil::fi {

    class Widget {
    public:
        /**
         * @brief Initialize a label widget.
         * @param w Widget to initialize.
         * @param x Horizontal position.
         * @param y Vertical position.
         * @param text Label text.
         * @return Status code indicating success or failure.
         * @note The C API determines text ownership.
         */
        static int32_t label(fossil_fi_widget_t& w, int x, int y, const std::string& text) {
            return fossil_fi_widget_label_create(&w, x, y, text.c_str());
        }
        /**
         * @brief Initialize a button widget.
         * @param w Widget to initialize.
         * @param x Horizontal position.
         * @param y Vertical position.
         * @param width Button width.
         * @param text Button text.
         * @return Status code indicating success or failure.
         * @note The C API determines text ownership.
         */
        static int32_t button(fossil_fi_widget_t& w, int x, int y, int width, const std::string& text) {
            return fossil_fi_widget_button_create(&w, x, y, width, text.c_str());
        }
        /**
         * @brief Initialize a progress widget.
         * @param w Widget to initialize.
         * @param x Horizontal position.
         * @param y Vertical position.
         * @param width Progress bar width.
         * @param max Maximum progress value.
         * @return Status code indicating success or failure.
         * @note The progress value range is 0 through max.
         */
        static int32_t progress(fossil_fi_widget_t& w, int x, int y, int width, int max) {
            return fossil_fi_widget_progress_create(&w, x, y, width, max);
        }
        /**
         * @brief Destroy a widget and free its owned resources.
         * @param w Widget to destroy.
         * @return No return value.
         * @note Do not use the widget after destroying it.
         */
        static void destroy(fossil_fi_widget_t& w) { fossil_fi_widget_destroy(&w); }
        /**
         * @brief Draw a widget on a screen.
         * @param w Widget to draw.
         * @param screen Screen that receives the widget.
         * @return No return value.
         * @note Drawing behavior depends on the widget state.
         */
        static void draw(fossil_fi_widget_t& w, Screen& screen) {
            fossil_fi_widget_draw(&w, screen.handle());
        }
        /**
         * @brief Pass an event to a widget.
         * @param w Widget receiving the event.
         * @param ev Event to process.
         * @return True if the event was consumed; otherwise false.
         * @note Handling behavior depends on the widget type and state.
         */
        static bool handle_event(fossil_fi_widget_t& w, const fossil_fi_event_t& ev) {
            return fossil_fi_widget_handle_event(&w, &ev);
        }
        /**
         * @brief Display a menu and obtain the selected choice.
         * @param prompt Prompt shown before the choices.
         * @param choices Menu choices.
         * @return Selected choice index, or an error or cancellation value.
         * @note Choice strings are passed to the C API for the duration of the call.
         */
        static int display_menu(const std::string& prompt,
                                const std::vector<std::string>& choices) {
            std::vector<const char*> ptrs;
            for (const auto& s : choices) ptrs.push_back(s.c_str());
            return fossil_fi_widget_display_menu(prompt.c_str(),
                                                ptrs.data(),
                                                static_cast<int>(ptrs.size()));
        }
        /**
         * @brief Show a progress bar.
         * @param progress Progress value to display.
         * @return No return value.
         * @note Display behavior is determined by the C API.
         */
        static void show_progress(int progress) {
            fossil_fi_widget_show_progress(progress);
        }
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_WIDGET_H */
