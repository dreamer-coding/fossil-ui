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

int32_t fossil_fi_terminal_init(fossil_fi_terminal_t *term)
{
    if (!term) return -1;
    memset(term, 0, sizeof(*term));
    term->cursor_visible = true;
    term->raw_mode = false;
    term->alt_screen = false;
    return fossil_fi_terminal_query_size(term);
}

void fossil_fi_terminal_shutdown(fossil_fi_terminal_t *term)
{
    if (!term) return;
    if (term->alt_screen)
        fossil_fi_terminal_set_alt_screen(term, false);
    if (term->raw_mode)
        fossil_fi_terminal_set_raw(term, false);
    if (!term->cursor_visible)
        fossil_fi_terminal_set_cursor_visible(term, true);

    free(term->platform);
    term->platform = NULL;
}

int32_t fossil_fi_terminal_set_raw(fossil_fi_terminal_t *term, bool enable)
{
    if (!term) return -1;
#if defined(_WIN32) || defined(_WIN64)
    static DWORD original_input_mode;
    static int saved = 0;
    HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    if (input == INVALID_HANDLE_VALUE) return -1;

    if (enable && !term->raw_mode) {
        if (!saved) {
            if (!GetConsoleMode(input, &original_input_mode))
                return -1;
            saved = 1;
        }

        DWORD raw_mode = original_input_mode;
        raw_mode &= ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_PROCESSED_INPUT);
        if (!SetConsoleMode(input, raw_mode))
            return -1;
        term->raw_mode = true;
    } else if (!enable && term->raw_mode && saved) {
        if (!SetConsoleMode(input, original_input_mode))
            return -1;
        term->raw_mode = false;
    }
#else
    static struct termios original;
    static int saved = 0;
    if (enable && !term->raw_mode) {
        if (!saved) {
            if (tcgetattr(STDIN_FILENO, &original) != 0)
                return -1;
            saved = 1;
        }
        struct termios raw = original;
        raw.c_lflag &= (tcflag_t)~(ICANON | ECHO | ISIG);
        raw.c_iflag &= (tcflag_t)~(IXON | ICRNL);
        raw.c_cc[VMIN]  = 0;
        raw.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0)
            return -1;
        term->raw_mode = true;
    } else if (!enable && term->raw_mode && saved) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
        term->raw_mode = false;
    }
#endif
    return 0;
}

int32_t fossil_fi_terminal_set_alt_screen(fossil_fi_terminal_t *term, bool enable)
{
    if (!term) return -1;
    if (enable && !term->alt_screen) {
        fossil_fi_terminal_puts(term, "\x1b[?1049h");
        term->alt_screen = true;
    } else if (!enable && term->alt_screen) {
        fossil_fi_terminal_puts(term, "\x1b[?1049l");
        term->alt_screen = false;
    }
    return 0;
}

void fossil_fi_terminal_set_cursor_visible(fossil_fi_terminal_t *term, bool visible)
{
    if (!term) return;
    fossil_fi_terminal_puts(term, visible ? "\x1b[?25h" : "\x1b[?25l");
    term->cursor_visible = visible;
}

void fossil_fi_terminal_move_cursor(fossil_fi_terminal_t *term, int row, int col)
{
    if (!term) return;
    char buf[32];
    snprintf(buf, sizeof(buf), "\x1b[%d;%dH", row, col);
    fossil_fi_terminal_puts(term, buf);
}

int32_t fossil_fi_terminal_query_size(fossil_fi_terminal_t *term)
{
    if (!term) return -1;
#if defined(_WIN32) || defined(_WIN64)
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        term->cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        term->rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        return 0;
    }
    term->cols = 80;
    term->rows = 24;
    return 1;
#else
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        term->cols = ws.ws_col;
        term->rows = ws.ws_row;
        return 0;
    }
    term->cols = 80;
    term->rows = 24;
    return 1;
#endif
}

int32_t fossil_fi_terminal_write(fossil_fi_terminal_t *term, const char *data, size_t len)
{
    if (!term) return -1;
    if (!data || len == 0) return 0;
    size_t written = fwrite(data, 1, len, stdout);
    fflush(stdout);
    return (written == len) ? 0 : -1;
}

int32_t fossil_fi_terminal_puts(fossil_fi_terminal_t *term, const char *str)
{
    if (!str) return -1;
    return fossil_fi_terminal_write(term, str, strlen(str));
}

void fossil_fi_terminal_clear(fossil_fi_terminal_t *term)
{
    fossil_fi_terminal_puts(term, "\x1b[2J\x1b[H");
}
