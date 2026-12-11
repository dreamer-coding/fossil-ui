/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * style.c — colour / attribute / markup helpers
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/style.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int32_t FOSSIL_FI_COLOR_ENABLE = 1;
int32_t FOSSIL_FI_STYLE_ENABLE = 1;

void fossil_fi_style_reset(fossil_fi_style_t *style)
{
    if (!style) return;
    style->fg = FOSSIL_FI_COLOR_DEFAULT;
    style->bg = FOSSIL_FI_COLOR_DEFAULT;
    style->attrs = FOSSIL_FI_ATTR_NONE;
}

static int color_to_ansi_fg(fossil_fi_color_t c)
{
    switch (c) {
        case FOSSIL_FI_COLOR_BLACK:          return 30;
        case FOSSIL_FI_COLOR_RED:            return 31;
        case FOSSIL_FI_COLOR_GREEN:          return 32;
        case FOSSIL_FI_COLOR_YELLOW:         return 33;
        case FOSSIL_FI_COLOR_BLUE:           return 34;
        case FOSSIL_FI_COLOR_MAGENTA:        return 35;
        case FOSSIL_FI_COLOR_CYAN:           return 36;
        case FOSSIL_FI_COLOR_WHITE:          return 37;
        case FOSSIL_FI_COLOR_BRIGHT_BLACK:   return 90;
        case FOSSIL_FI_COLOR_BRIGHT_RED:     return 91;
        case FOSSIL_FI_COLOR_BRIGHT_GREEN:   return 92;
        case FOSSIL_FI_COLOR_BRIGHT_YELLOW:  return 93;
        case FOSSIL_FI_COLOR_BRIGHT_BLUE:    return 94;
        case FOSSIL_FI_COLOR_BRIGHT_MAGENTA: return 95;
        case FOSSIL_FI_COLOR_BRIGHT_CYAN:    return 96;
        case FOSSIL_FI_COLOR_BRIGHT_WHITE:   return 97;
        default: return 39; /* default */
    }
}

static int color_to_ansi_bg(fossil_fi_color_t c)
{
    switch (c) {
        case FOSSIL_FI_COLOR_BLACK:          return 40;
        case FOSSIL_FI_COLOR_RED:            return 41;
        case FOSSIL_FI_COLOR_GREEN:          return 42;
        case FOSSIL_FI_COLOR_YELLOW:         return 43;
        case FOSSIL_FI_COLOR_BLUE:           return 44;
        case FOSSIL_FI_COLOR_MAGENTA:        return 45;
        case FOSSIL_FI_COLOR_CYAN:           return 46;
        case FOSSIL_FI_COLOR_WHITE:          return 47;
        case FOSSIL_FI_COLOR_BRIGHT_BLACK:   return 100;
        case FOSSIL_FI_COLOR_BRIGHT_RED:     return 101;
        case FOSSIL_FI_COLOR_BRIGHT_GREEN:   return 102;
        case FOSSIL_FI_COLOR_BRIGHT_YELLOW:  return 103;
        case FOSSIL_FI_COLOR_BRIGHT_BLUE:    return 104;
        case FOSSIL_FI_COLOR_BRIGHT_MAGENTA: return 105;
        case FOSSIL_FI_COLOR_BRIGHT_CYAN:    return 106;
        case FOSSIL_FI_COLOR_BRIGHT_WHITE:   return 107;
        default: return 49;
    }
}

int32_t fossil_fi_style_to_ansi(const fossil_fi_style_t *style,
                                char *buf, size_t buf_size)
{
    if (!style || !buf || buf_size < 16) return -1;
    if (!FOSSIL_FI_COLOR_ENABLE && !FOSSIL_FI_STYLE_ENABLE) {
        buf[0] = '\0';
        return 0;
    }

    int n = snprintf(buf, buf_size, "\x1b[0");
    if (style->attrs & FOSSIL_FI_ATTR_BOLD)      n += snprintf(buf + n, buf_size - (size_t)n, ";1");
    if (style->attrs & FOSSIL_FI_ATTR_DIM)       n += snprintf(buf + n, buf_size - (size_t)n, ";2");
    if (style->attrs & FOSSIL_FI_ATTR_ITALIC)    n += snprintf(buf + n, buf_size - (size_t)n, ";3");
    if (style->attrs & FOSSIL_FI_ATTR_UNDERLINE) n += snprintf(buf + n, buf_size - (size_t)n, ";4");
    if (style->attrs & FOSSIL_FI_ATTR_BLINK)     n += snprintf(buf + n, buf_size - (size_t)n, ";5");
    if (style->attrs & FOSSIL_FI_ATTR_REVERSE)   n += snprintf(buf + n, buf_size - (size_t)n, ";7");
    if (style->attrs & FOSSIL_FI_ATTR_HIDDEN)    n += snprintf(buf + n, buf_size - (size_t)n, ";8");
    if (style->attrs & FOSSIL_FI_ATTR_STRIKE)    n += snprintf(buf + n, buf_size - (size_t)n, ";9");

    n += snprintf(buf + n, buf_size - (size_t)n, ";%d", color_to_ansi_fg(style->fg));
    n += snprintf(buf + n, buf_size - (size_t)n, ";%d", color_to_ansi_bg(style->bg));
    n += snprintf(buf + n, buf_size - (size_t)n, "m");
    return n;
}

/* Very small markup parser: {red}, {bold}, {bg:yellow}, {red,bold}, {reset} */
int32_t fossil_fi_style_parse_markup(const char *markup,
                                     fossil_fi_style_t *out_style)
{
    if (!markup || !out_style) return -1;
    fossil_fi_style_reset(out_style);
    if (*markup != '{') return -1;

    const char *p = markup + 1;
    char token[32];
    int ti = 0;

    while (*p && *p != '}') {
        if (*p == ',' || *p == ':') {
            token[ti] = '\0';
            /* handle token */
            if (strcmp(token, "reset") == 0) {
                fossil_fi_style_reset(out_style);
            } else if (strcmp(token, "bold") == 0) {
                out_style->attrs |= FOSSIL_FI_ATTR_BOLD;
            } else if (strcmp(token, "dim") == 0) {
                out_style->attrs |= FOSSIL_FI_ATTR_DIM;
            } else if (strcmp(token, "italic") == 0) {
                out_style->attrs |= FOSSIL_FI_ATTR_ITALIC;
            } else if (strcmp(token, "underline") == 0) {
                out_style->attrs |= FOSSIL_FI_ATTR_UNDERLINE;
            } else if (strcmp(token, "bg") == 0) {
                /* next token is the colour name after ':' */
            } else {
                /* try as colour name */
                if (strcmp(token, "red") == 0) out_style->fg = FOSSIL_FI_COLOR_RED;
                else if (strcmp(token, "green") == 0) out_style->fg = FOSSIL_FI_COLOR_GREEN;
                else if (strcmp(token, "blue") == 0) out_style->fg = FOSSIL_FI_COLOR_BLUE;
                else if (strcmp(token, "yellow") == 0) out_style->fg = FOSSIL_FI_COLOR_YELLOW;
                else if (strcmp(token, "cyan") == 0) out_style->fg = FOSSIL_FI_COLOR_CYAN;
                else if (strcmp(token, "magenta") == 0) out_style->fg = FOSSIL_FI_COLOR_MAGENTA;
                else if (strcmp(token, "white") == 0) out_style->fg = FOSSIL_FI_COLOR_WHITE;
                else if (strcmp(token, "black") == 0) out_style->fg = FOSSIL_FI_COLOR_BLACK;
            }
            ti = 0;
            if (*p == ':') {
                /* next token is bg colour */
                p++;
                ti = 0;
                while (*p && *p != '}' && *p != ',') {
                    if (ti < (int)sizeof(token) - 1) token[ti++] = (char)tolower((unsigned char)*p);
                    p++;
                }
                token[ti] = '\0';
                if (strcmp(token, "red") == 0) out_style->bg = FOSSIL_FI_COLOR_RED;
                else if (strcmp(token, "green") == 0) out_style->bg = FOSSIL_FI_COLOR_GREEN;
                else if (strcmp(token, "blue") == 0) out_style->bg = FOSSIL_FI_COLOR_BLUE;
                else if (strcmp(token, "yellow") == 0) out_style->bg = FOSSIL_FI_COLOR_YELLOW;
                else if (strcmp(token, "cyan") == 0) out_style->bg = FOSSIL_FI_COLOR_CYAN;
                else if (strcmp(token, "magenta") == 0) out_style->bg = FOSSIL_FI_COLOR_MAGENTA;
                else if (strcmp(token, "white") == 0) out_style->bg = FOSSIL_FI_COLOR_WHITE;
                else if (strcmp(token, "black") == 0) out_style->bg = FOSSIL_FI_COLOR_BLACK;
                ti = 0;
                continue;
            }
            p++;
            continue;
        }
        if (ti < (int)sizeof(token) - 1)
            token[ti++] = (char)tolower((unsigned char)*p);
        p++;
    }
    if (ti > 0) {
        token[ti] = '\0';
        if (strcmp(token, "bold") == 0) out_style->attrs |= FOSSIL_FI_ATTR_BOLD;
        else if (strcmp(token, "red") == 0) out_style->fg = FOSSIL_FI_COLOR_RED;
        else if (strcmp(token, "green") == 0) out_style->fg = FOSSIL_FI_COLOR_GREEN;
        else if (strcmp(token, "blue") == 0) out_style->fg = FOSSIL_FI_COLOR_BLUE;
        else if (strcmp(token, "yellow") == 0) out_style->fg = FOSSIL_FI_COLOR_YELLOW;
        else if (strcmp(token, "reset") == 0) fossil_fi_style_reset(out_style);
    }
    if (*p == '}') p++;
    return (int32_t)(p - markup);
}

void fossil_fi_style_apply_color(const char *name)
{
    if (!name || !FOSSIL_FI_COLOR_ENABLE) return;

    fossil_fi_color_t color = FOSSIL_FI_COLOR_DEFAULT;
    if (strcmp(name, "black") == 0) color = FOSSIL_FI_COLOR_BLACK;
    else if (strcmp(name, "red") == 0) color = FOSSIL_FI_COLOR_RED;
    else if (strcmp(name, "green") == 0) color = FOSSIL_FI_COLOR_GREEN;
    else if (strcmp(name, "yellow") == 0) color = FOSSIL_FI_COLOR_YELLOW;
    else if (strcmp(name, "blue") == 0) color = FOSSIL_FI_COLOR_BLUE;
    else if (strcmp(name, "magenta") == 0) color = FOSSIL_FI_COLOR_MAGENTA;
    else if (strcmp(name, "cyan") == 0) color = FOSSIL_FI_COLOR_CYAN;
    else if (strcmp(name, "white") == 0) color = FOSSIL_FI_COLOR_WHITE;
    else if (strcmp(name, "bright_black") == 0) color = FOSSIL_FI_COLOR_BRIGHT_BLACK;
    else if (strcmp(name, "bright_red") == 0) color = FOSSIL_FI_COLOR_BRIGHT_RED;
    else if (strcmp(name, "bright_green") == 0) color = FOSSIL_FI_COLOR_BRIGHT_GREEN;
    else if (strcmp(name, "bright_yellow") == 0) color = FOSSIL_FI_COLOR_BRIGHT_YELLOW;
    else if (strcmp(name, "bright_blue") == 0) color = FOSSIL_FI_COLOR_BRIGHT_BLUE;
    else if (strcmp(name, "bright_magenta") == 0) color = FOSSIL_FI_COLOR_BRIGHT_MAGENTA;
    else if (strcmp(name, "bright_cyan") == 0) color = FOSSIL_FI_COLOR_BRIGHT_CYAN;
    else if (strcmp(name, "bright_white") == 0) color = FOSSIL_FI_COLOR_BRIGHT_WHITE;

    printf("\x1b[%dm", color_to_ansi_fg(color));
}

void fossil_fi_style_apply_bg(const char *name)
{
    if (!name || !FOSSIL_FI_COLOR_ENABLE) return;

    fossil_fi_color_t color = FOSSIL_FI_COLOR_DEFAULT;
    if (strcmp(name, "black") == 0) color = FOSSIL_FI_COLOR_BLACK;
    else if (strcmp(name, "red") == 0) color = FOSSIL_FI_COLOR_RED;
    else if (strcmp(name, "green") == 0) color = FOSSIL_FI_COLOR_GREEN;
    else if (strcmp(name, "yellow") == 0) color = FOSSIL_FI_COLOR_YELLOW;
    else if (strcmp(name, "blue") == 0) color = FOSSIL_FI_COLOR_BLUE;
    else if (strcmp(name, "magenta") == 0) color = FOSSIL_FI_COLOR_MAGENTA;
    else if (strcmp(name, "cyan") == 0) color = FOSSIL_FI_COLOR_CYAN;
    else if (strcmp(name, "white") == 0) color = FOSSIL_FI_COLOR_WHITE;
    else if (strcmp(name, "bright_black") == 0) color = FOSSIL_FI_COLOR_BRIGHT_BLACK;
    else if (strcmp(name, "bright_red") == 0) color = FOSSIL_FI_COLOR_BRIGHT_RED;
    else if (strcmp(name, "bright_green") == 0) color = FOSSIL_FI_COLOR_BRIGHT_GREEN;
    else if (strcmp(name, "bright_yellow") == 0) color = FOSSIL_FI_COLOR_BRIGHT_YELLOW;
    else if (strcmp(name, "bright_blue") == 0) color = FOSSIL_FI_COLOR_BRIGHT_BLUE;
    else if (strcmp(name, "bright_magenta") == 0) color = FOSSIL_FI_COLOR_BRIGHT_MAGENTA;
    else if (strcmp(name, "bright_cyan") == 0) color = FOSSIL_FI_COLOR_BRIGHT_CYAN;
    else if (strcmp(name, "bright_white") == 0) color = FOSSIL_FI_COLOR_BRIGHT_WHITE;

    printf("\x1b[%dm", color_to_ansi_bg(color));
}

void fossil_fi_style_apply_attr(const char *name)
{
    if (!name || !FOSSIL_FI_STYLE_ENABLE) return;

    int code = 0;
    if (strcmp(name, "reset") == 0) code = 0;
    else if (strcmp(name, "bold") == 0) code = 1;
    else if (strcmp(name, "dim") == 0) code = 2;
    else if (strcmp(name, "italic") == 0) code = 3;
    else if (strcmp(name, "underline") == 0) code = 4;
    else if (strcmp(name, "blink") == 0) code = 5;
    else if (strcmp(name, "reverse") == 0) code = 7;
    else if (strcmp(name, "hidden") == 0) code = 8;
    else if (strcmp(name, "strike") == 0) code = 9;
    else return;

    printf("\x1b[%dm", code);
}
