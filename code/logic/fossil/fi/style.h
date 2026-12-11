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
 * @brief Reset a style to terminal defaults.
 * @param style Style object to reset.
 * @return None.
 * @note The pointer must refer to a valid style object.
 */
void fossil_fi_style_reset(fossil_fi_style_t *style);

/**
 * @brief Generate ANSI sequences for a style.
 * @param style Style to convert.
 * @param buf Destination buffer for the generated sequence.
 * @param buf_size Size of the destination buffer in bytes.
 * @return Number of bytes generated, or a negative value on error.
 * @note This generates text only; higher layers send it to the screen.
 */
int32_t fossil_fi_style_to_ansi(const fossil_fi_style_t *style,
                                char *buf, size_t buf_size);

/**
 * @brief Parse a simple style markup fragment.
 * @param markup Markup fragment to parse, such as "{red,bold}".
 * @param out_style Style object to receive the parsed values.
 * @return Number of characters consumed, or a negative value on error.
 * @note Markup can contain colour and attribute names.
 */
int32_t fossil_fi_style_parse_markup(const char *markup,
                                     fossil_fi_style_t *out_style);

/**
 * @brief Apply a named foreground colour.
 * @param name Name of the colour to apply.
 * @return None.
 * @note Compatibility helper for migration from fossil-io.
 */
void fossil_fi_style_apply_color(const char *name);

/**
 * @brief Apply a named background colour.
 * @param name Name of the background colour to apply.
 * @return None.
 * @note Compatibility helper for migration from fossil-io.
 */
void fossil_fi_style_apply_bg(const char *name);

/**
 * @brief Apply a named text attribute.
 * @param name Name of the attribute to apply.
 * @return None.
 * @note Compatibility helper for migration from fossil-io.
 */
void fossil_fi_style_apply_attr(const char *name);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil::fi {

    class Style {
    public:
        /**
         * @brief Initialize this style to terminal defaults.
         * @param None.
         * @return None.
         * @note Uses the C style reset function.
         */
        Style() { fossil_fi_style_reset(&style_); }

        /**
         * @brief Reset this style to terminal defaults.
         * @param None.
         * @return None.
         * @note Existing foreground, background, and attributes are cleared.
         */
        void reset() { fossil_fi_style_reset(&style_); }

        /**
         * @brief Set the foreground colour.
         * @param c Foreground colour to assign.
         * @return None.
         * @note The colour value is stored without validation.
         */
        void set_fg(fossil_fi_color_t c) { style_.fg = c; }

        /**
         * @brief Set the background colour.
         * @param c Background colour to assign.
         * @return None.
         * @note The colour value is stored without validation.
         */
        void set_bg(fossil_fi_color_t c) { style_.bg = c; }

        /**
         * @brief Replace the style attributes.
         * @param a Attribute bitmask to assign.
         * @return None.
         * @note Existing attributes are overwritten.
         */
        void set_attr(uint32_t a) { style_.attrs = a; }

        /**
         * @brief Add an attribute to the style.
         * @param a Attribute bit to add.
         * @return None.
         * @note Existing attributes are preserved.
         */
        void add_attr(fossil_fi_attr_t a) { style_.attrs |= static_cast<uint32_t>(a); }

        /**
         * @brief Generate the ANSI sequence for this style.
         * @param buf Destination buffer for the generated sequence.
         * @param size Size of the destination buffer in bytes.
         * @return Number of bytes generated, or a negative value on error.
         * @note This generates text only; it does not write to the screen.
         */
        int32_t to_ansi(char *buf, size_t size) const {
            return fossil_fi_style_to_ansi(&style_, buf, size);
        }

        /**
         * @brief Parse markup into a Style object.
         * @param markup Markup fragment to parse.
         * @param out Style object to receive the parsed values.
         * @return Number of characters consumed, or a negative value on error.
         * @note Parsing is performed by the C style parser.
         */
        static int32_t parse_markup(const char *markup, Style& out) {
            return fossil_fi_style_parse_markup(markup, &out.style_);
        }

        /**
         * @brief Get a mutable pointer to the underlying style data.
         * @param None.
         * @return Pointer to the underlying style data.
         * @note The pointer remains valid for the lifetime of this object.
         */
        fossil_fi_style_t* handle() { return &style_; }

        /**
         * @brief Get a read-only pointer to the underlying style data.
         * @param None.
         * @return Const pointer to the underlying style data.
         * @note The pointer remains valid for the lifetime of this object.
         */
        const fossil_fi_style_t* handle() const { return &style_; }

    private:
        fossil_fi_style_t style_{};
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_STYLE_H */
