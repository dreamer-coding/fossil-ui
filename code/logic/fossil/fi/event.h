/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Input event abstraction (keyboard, mouse when available, resize, timers).
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_EVENT_H
#define FOSSIL_FI_EVENT_H

#include "terminal.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FOSSIL_FI_EVENT_NONE = 0,
    FOSSIL_FI_EVENT_KEY,
    FOSSIL_FI_EVENT_MOUSE,
    FOSSIL_FI_EVENT_RESIZE,
    FOSSIL_FI_EVENT_TIMER
} fossil_fi_event_type_t;

typedef enum {
    FOSSIL_FI_KEY_UNKNOWN = 0,
    FOSSIL_FI_KEY_CHAR,          /* printable character in .codepoint */
    FOSSIL_FI_KEY_ENTER,
    FOSSIL_FI_KEY_ESC,
    FOSSIL_FI_KEY_BACKSPACE,
    FOSSIL_FI_KEY_TAB,
    FOSSIL_FI_KEY_UP,
    FOSSIL_FI_KEY_DOWN,
    FOSSIL_FI_KEY_LEFT,
    FOSSIL_FI_KEY_RIGHT,
    FOSSIL_FI_KEY_HOME,
    FOSSIL_FI_KEY_END,
    FOSSIL_FI_KEY_PAGEUP,
    FOSSIL_FI_KEY_PAGEDOWN,
    FOSSIL_FI_KEY_INSERT,
    FOSSIL_FI_KEY_DELETE,
    FOSSIL_FI_KEY_F1,
    FOSSIL_FI_KEY_F2,
    FOSSIL_FI_KEY_F3,
    FOSSIL_FI_KEY_F4,
    FOSSIL_FI_KEY_F5,
    FOSSIL_FI_KEY_F6,
    FOSSIL_FI_KEY_F7,
    FOSSIL_FI_KEY_F8,
    FOSSIL_FI_KEY_F9,
    FOSSIL_FI_KEY_F10,
    FOSSIL_FI_KEY_F11,
    FOSSIL_FI_KEY_F12
} fossil_fi_key_t;

typedef struct fossil_fi_event {
    fossil_fi_event_type_t type;
    union {
        struct {
            fossil_fi_key_t key;
            uint32_t        codepoint; /* for KEY_CHAR */
            bool            ctrl;
            bool            alt;
            bool            shift;
        } key;
        struct {
            int  x, y;
            int  button;               /* 1=left, 2=middle, 3=right, … */
            bool pressed;
        } mouse;
        struct {
            int rows, cols;
        } resize;
        struct {
            uint64_t id;
        } timer;
    } data;
} fossil_fi_event_t;

/**
 * @brief Poll for the next event without blocking.
 * @param this_term Terminal to poll for events.
 * @param out Event structure to fill when an event is available.
 * @return true if an event was filled; otherwise false.
 * @note This function does not wait for an event.
 */
bool fossil_fi_event_poll(fossil_fi_terminal_t *this_term, fossil_fi_event_t *out);

/**
 * @brief Wait for the next event, up to the specified timeout.
 * @param this_term Terminal to wait for events on.
 * @param out Event structure to fill when an event is available.
 * @param timeout_ms Maximum wait in milliseconds; 0 polls immediately and -1 waits indefinitely.
 * @return true if an event was filled; otherwise false.
 * @note A timeout of 0 makes this function non-blocking.
 */
bool fossil_fi_event_wait(fossil_fi_terminal_t *this_term,
                          fossil_fi_event_t *out,
                          int timeout_ms);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil::fi {

    class Event {
    public:
        /**
         * @brief Poll for the next event without blocking.
         * @param this_term Terminal to poll for events.
         * @param out Event structure to fill when an event is available.
         * @return true if an event was filled; otherwise false.
         * @note This function does not wait for an event.
         */
        static bool poll(Terminal& this_term, fossil_fi_event_t& out) {
            return fossil_fi_event_poll(this_term.handle(), &out);
        }

        /**
         * @brief Wait for the next event, up to the specified timeout.
         * @param this_term Terminal to wait for events on.
         * @param out Event structure to fill when an event is available.
         * @param timeout_ms Maximum wait in milliseconds; 0 polls immediately and -1 waits indefinitely.
         * @return true if an event was filled; otherwise false.
         * @note A timeout of 0 makes this function non-blocking.
         */
        static bool wait(Terminal& this_term, fossil_fi_event_t& out, int timeout_ms = -1) {
            return fossil_fi_event_wait(this_term.handle(), &out, timeout_ms);
        }
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_EVENT_H */
