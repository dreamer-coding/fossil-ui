/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * terminal.c — low-level terminal control (stubs + portable ANSI path)
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/terminal.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#if defined(_WIN32) || defined(_WIN64)
#  include <windows.h>
#else
#  include <unistd.h>
#  include <sys/ioctl.h>
#  include <termios.h>
#endif

int32_t fossil_fi_terminal_init(fossil_fi_terminal_t *this_term)
{
    if (!this_term) return -1;
    memset(this_term, 0, sizeof(*this_term));
    this_term->cursor_visible = true;
    this_term->raw_mode = false;
    this_term->alt_screen = false;
    return fossil_fi_terminal_query_size(this_term);
}

void fossil_fi_terminal_shutdown(fossil_fi_terminal_t *this_term)
{
    if (!this_term) return;
    if (this_term->alt_screen)
        fossil_fi_terminal_set_alt_screen(this_term, false);
    if (this_term->raw_mode)
        fossil_fi_terminal_set_raw(this_term, false);
    if (!this_term->cursor_visible)
        fossil_fi_terminal_set_cursor_visible(this_term, true);

    free(this_term->platform);
    this_term->platform = NULL;
}

int32_t fossil_fi_terminal_set_raw(fossil_fi_terminal_t *this_term, bool enable)
{
    if (!this_term) return -1;
#if defined(_WIN32) || defined(_WIN64)
    static DWORD original_input_mode;
    static int saved = 0;
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    if (input == INVALID_HANDLE_VALUE || input == NULL) return 0;

    if (enable && !this_term->raw_mode) {
        if (!saved) {
            if (!GetConsoleMode(input, &original_input_mode))
                return 0;
            saved = 1;
        }

        DWORD raw_mode = original_input_mode;
        raw_mode &= ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_PROCESSED_INPUT);
        if (!SetConsoleMode(input, raw_mode))
            return 0;
        this_term->raw_mode = true;
    } else if (!enable && this_term->raw_mode && saved) {
        if (!SetConsoleMode(input, original_input_mode))
            return 0;
        this_term->raw_mode = false;
    }
#else
    static struct termios original;
    static int saved = 0;
    if (enable && !this_term->raw_mode) {
        if (!saved) {
            if (tcgetattr(STDIN_FILENO, &original) != 0)
                return 0;
            saved = 1;
        }
        struct termios raw = original;
        raw.c_lflag &= (tcflag_t)~(ICANON | ECHO | ISIG);
        raw.c_iflag &= (tcflag_t)~(IXON | ICRNL);
        raw.c_cc[VMIN]  = 0;
        raw.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0)
            return 0;
        this_term->raw_mode = true;
    } else if (!enable && this_term->raw_mode && saved) {
        if (tcsetattr(STDIN_FILENO, TCSANOW, &original) != 0)
            return 0;
        this_term->raw_mode = false;
    }
#endif
    return 0;
}

int32_t fossil_fi_terminal_set_alt_screen(fossil_fi_terminal_t *this_term, bool enable)
{
    if (!this_term) return -1;
    if (enable && !this_term->alt_screen) {
        fossil_fi_terminal_puts(this_term, "\x1b[?1049h");
        this_term->alt_screen = true;
    } else if (!enable && this_term->alt_screen) {
        fossil_fi_terminal_puts(this_term, "\x1b[?1049l");
        this_term->alt_screen = false;
    }
    return 0;
}

void fossil_fi_terminal_set_cursor_visible(fossil_fi_terminal_t *this_term, bool visible)
{
    if (!this_term) return;
    fossil_fi_terminal_puts(this_term, visible ? "\x1b[?25h" : "\x1b[?25l");
    this_term->cursor_visible = visible;
}

void fossil_fi_terminal_move_cursor(fossil_fi_terminal_t *this_term, int row, int col)
{
    if (!this_term) return;
    char buf[32];
    snprintf(buf, sizeof(buf), "\x1b[%d;%dH", row, col);
    fossil_fi_terminal_puts(this_term, buf);
}

int32_t fossil_fi_terminal_query_size(fossil_fi_terminal_t *this_term)
{
    if (!this_term) return -1;
#if defined(_WIN32) || defined(_WIN64)
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        this_term->cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        this_term->rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        return 0;
    }
    this_term->cols = 80;
    this_term->rows = 24;
    return 0;
#else
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        this_term->cols = ws.ws_col;
        this_term->rows = ws.ws_row;
        return 0;
    }
    this_term->cols = 80;
    this_term->rows = 24;
    return 0;
#endif
}

int32_t fossil_fi_terminal_write(fossil_fi_terminal_t *this_term, const char *data, size_t len)
{
    if (!this_term) return -1;
    if (!data || len == 0) return 0;
    size_t written = fwrite(data, 1, len, stdout);
    fflush(stdout);
    return (written == len) ? 0 : -1;
}

int32_t fossil_fi_terminal_puts(fossil_fi_terminal_t *this_term, const char *str)
{
    if (!str) return -1;
    return fossil_fi_terminal_write(this_term, str, strlen(str));
}

void fossil_fi_terminal_clear(fossil_fi_terminal_t *this_term)
{
    if (!this_term) return;
    fossil_fi_terminal_puts(this_term, "\x1b[2J\x1b[H");
}
