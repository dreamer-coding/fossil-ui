/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * event.c — keyboard / resize event polling (basic portable stub)
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/event.h"
#include <string.h>
#include <stdio.h>

#if defined(_WIN32) || defined(_WIN64)
#  include <windows.h>
#  include <conio.h>
#else
#  include <unistd.h>
#  include <sys/select.h>
#  include <termios.h>
#endif

bool fossil_fi_event_poll(fossil_fi_terminal_t *this_term, fossil_fi_event_t *out)
{
    return fossil_fi_event_wait(this_term, out, 0);
}

bool fossil_fi_event_wait(fossil_fi_terminal_t *this_term,
                          fossil_fi_event_t *out,
                          int timeout_ms)
{
    if (!this_term || !out) return false;
    memset(out, 0, sizeof(*out));

#if defined(_WIN32) || defined(_WIN64)
    if (timeout_ms < 0) timeout_ms = 0x7fffffff;
    /* simplified: check for key */
    if (_kbhit()) {
        int ch = _getch();
        out->type = FOSSIL_FI_EVENT_KEY;
        if (ch == 0 || ch == 0xE0) {
            ch = _getch();
            switch (ch) {
                case 72: out->data.key.key = FOSSIL_FI_KEY_UP; break;
                case 80: out->data.key.key = FOSSIL_FI_KEY_DOWN; break;
                case 75: out->data.key.key = FOSSIL_FI_KEY_LEFT; break;
                case 77: out->data.key.key = FOSSIL_FI_KEY_RIGHT; break;
                default: out->data.key.key = FOSSIL_FI_KEY_UNKNOWN; break;
            }
        } else if (ch == 13) {
            out->data.key.key = FOSSIL_FI_KEY_ENTER;
        } else if (ch == 27) {
            out->data.key.key = FOSSIL_FI_KEY_ESC;
        } else if (ch == 8) {
            out->data.key.key = FOSSIL_FI_KEY_BACKSPACE;
        } else {
            out->data.key.key = FOSSIL_FI_KEY_CHAR;
            out->data.key.codepoint = (uint32_t)ch;
        }
        return true;
    }
    if (timeout_ms > 0) Sleep((DWORD)timeout_ms);
    return false;
#else
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    struct timeval tv;
    struct timeval *ptv = NULL;
    if (timeout_ms >= 0) {
        tv.tv_sec  = timeout_ms / 1000;
        tv.tv_usec = (timeout_ms % 1000) * 1000;
        ptv = &tv;
    }
    int ready = select(STDIN_FILENO + 1, &fds, NULL, NULL, ptv);
    if (ready <= 0) return false;

    unsigned char buf[8];
    ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
    if (n <= 0) return false;

    out->type = FOSSIL_FI_EVENT_KEY;
    if (n == 1) {
        if (buf[0] == 0x1b) {
            out->data.key.key = FOSSIL_FI_KEY_ESC;
        } else if (buf[0] == '\n' || buf[0] == '\r') {
            out->data.key.key = FOSSIL_FI_KEY_ENTER;
        } else if (buf[0] == 0x7f || buf[0] == 0x08) {
            out->data.key.key = FOSSIL_FI_KEY_BACKSPACE;
        } else if (buf[0] == '\t') {
            out->data.key.key = FOSSIL_FI_KEY_TAB;
        } else {
            out->data.key.key = FOSSIL_FI_KEY_CHAR;
            out->data.key.codepoint = buf[0];
        }
        return true;
    }
    /* simple CSI sequences for arrows */
    if (n >= 3 && buf[0] == 0x1b && buf[1] == '[') {
        switch (buf[2]) {
            case 'A': out->data.key.key = FOSSIL_FI_KEY_UP; break;
            case 'B': out->data.key.key = FOSSIL_FI_KEY_DOWN; break;
            case 'C': out->data.key.key = FOSSIL_FI_KEY_RIGHT; break;
            case 'D': out->data.key.key = FOSSIL_FI_KEY_LEFT; break;
            case 'H': out->data.key.key = FOSSIL_FI_KEY_HOME; break;
            case 'F': out->data.key.key = FOSSIL_FI_KEY_END; break;
            default:  out->data.key.key = FOSSIL_FI_KEY_UNKNOWN; break;
        }
        return true;
    }
    out->data.key.key = FOSSIL_FI_KEY_UNKNOWN;
    return true;
#endif
}
