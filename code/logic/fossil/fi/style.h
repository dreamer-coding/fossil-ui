/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Style, colour, and attribute management. This module is the intended
 * permanent home for the rich markup and colour helpers that currently live
 * in fossil-io/output.h.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_STYLE_H
#define FOSSIL_FI_STYLE_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Global enable flags (mirrors the spirit of fossil-io) */
extern int32_t FOSSIL_FI_COLOR_ENABLE;
extern int32_t FOSSIL_FI_STYLE_ENABLE;

/* Basic colour identifiers (extendable later) */
typedef enum {
    FOSSIL_FI_COLOR_DEFAULT = 0,
    FOSSIL_FI_COLOR_BLACK,
    FOSSIL_FI_COLOR_RED,
    FOSSIL_FI_COLOR_GREEN,
    FOSSIL_FI_COLOR_YELLOW,
    FOSSIL_FI_COLOR_BLUE,
    FOSSIL_FI_COLOR_MAGENTA,
    FOSSIL_FI_COLOR_CYAN,
    FOSSIL_FI_COLOR_WHITE,
    FOSSIL_FI_COLOR_BRIGHT_BLACK,
    FOSSIL_FI_COLOR_BRIGHT_RED,
    FOSSIL_FI_COLOR_BRIGHT_GREEN,
    FOSSIL_FI_COLOR_BRIGHT_YELLOW,
    FOSSIL_FI_COLOR_BRIGHT_BLUE,
    FOSSIL_FI_COLOR_BRIGHT_MAGENTA,
    FOSSIL_FI_COLOR_BRIGHT_CYAN,
    FOSSIL_FI_COLOR_BRIGHT_WHITE
} fossil_fi_color_t;

typedef enum {
    FOSSIL_FI_ATTR_NONE      = 0,
    FOSSIL_FI_ATTR_BOLD      = 1 << 0,
    FOSSIL_FI_ATTR_DIM       = 1 << 1,
    FOSSIL_FI_ATTR_ITALIC    = 1 << 2,
    FOSSIL_FI_ATTR_UNDERLINE = 1 << 3,
    FOSSIL_FI_ATTR_BLINK     = 1 << 4,
    FOSSIL_FI_ATTR_REVERSE   = 1 << 5,
    FOSSIL_FI_ATTR_HIDDEN    = 1 << 6,
    FOSSIL_FI_ATTR_STRIKE    = 1 << 7
} fossil_fi_attr_t;

typedef struct fossil_fi_style {
    fossil_fi_color_t fg;
    fossil_fi_color_t bg;
    uint32_t          attrs;   /* bitmask of fossil_fi_attr_t */
} fossil_fi_style_t;

/**
 * Reset style to terminal defaults.
 */
void fossil_fi_style_reset(fossil_fi_style_t *style);

/**
 * Apply a style by emitting the corresponding ANSI (or platform) sequences
 * to the given terminal write callback / buffer.
 * For now this is a pure string generator; higher layers push it to the screen.
 */
int32_t fossil_fi_style_to_ansi(const fossil_fi_style_t *style,
                                char *buf, size_t buf_size);

/**
 * Parse a simple markup fragment such as "{red,bold}" or "{bg:yellow}".
 * Returns number of characters consumed or negative on error.
 */
int32_t fossil_fi_style_parse_markup(const char *markup,
                                     fossil_fi_style_t *out_style);

/**
 * Apply named colour / attribute strings (compat helpers for migration
 * from fossil-io).
 */
void fossil_fi_style_apply_color(const char *name);
void fossil_fi_style_apply_bg(const char *name);
void fossil_fi_style_apply_attr(const char *name);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil {
namespace fi {

class Style {
public:
    Style() { fossil_fi_style_reset(&style_); }

    void reset() { fossil_fi_style_reset(&style_); }
    void set_fg(fossil_fi_color_t c) { style_.fg = c; }
    void set_bg(fossil_fi_color_t c) { style_.bg = c; }
    void set_attr(uint32_t a) { style_.attrs = a; }
    void add_attr(fossil_fi_attr_t a) { style_.attrs |= static_cast<uint32_t>(a); }

    int32_t to_ansi(char *buf, size_t size) const {
        return fossil_fi_style_to_ansi(&style_, buf, size);
    }

    static int32_t parse_markup(const char *markup, Style& out) {
        return fossil_fi_style_parse_markup(markup, &out.style_);
    }

    fossil_fi_style_t* handle() { return &style_; }
    const fossil_fi_style_t* handle() const { return &style_; }

private:
    fossil_fi_style_t style_{};
};

} /* namespace fi */
} /* namespace fossil */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_STYLE_H */
