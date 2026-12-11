/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Simple layout helpers (box, horizontal/vertical stack, grid).
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_LAYOUT_H
#define FOSSIL_FI_LAYOUT_H

#include "widget.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FOSSIL_FI_LAYOUT_HORIZONTAL = 0,
    FOSSIL_FI_LAYOUT_VERTICAL,
    FOSSIL_FI_LAYOUT_GRID
} fossil_fi_layout_kind_t;

typedef struct fossil_fi_layout {
    fossil_fi_layout_kind_t kind;
    int                     x, y, width, height;
    int                     gap;
    int                     columns;   /* for grid */
    fossil_fi_widget_t    **children;
    int                     child_count;
    int                     child_capacity;
} fossil_fi_layout_t;

/**
 * @brief Create a layout with the specified kind and bounds.
 * @param layout Pointer to the layout to initialize.
 * @param kind Layout kind to use.
 * @param x Horizontal position of the layout.
 * @param y Vertical position of the layout.
 * @param width Width of the layout.
 * @param height Height of the layout.
 * @return Status code indicating success or failure.
 * @note The layout must remain valid for the lifetime of its contents.
 */
int32_t fossil_fi_layout_create(fossil_fi_layout_t *layout,
                                fossil_fi_layout_kind_t kind,
                                int x, int y, int width, int height);

/**
 * @brief Destroy a layout and release its allocated resources.
 * @param layout Pointer to the layout to destroy.
 * @return void
 * @note The layout's children are not destroyed by this function.
 */
void fossil_fi_layout_destroy(fossil_fi_layout_t *layout);

/**
 * @brief Add a child widget to a layout.
 * @param layout Pointer to the layout that receives the child.
 * @param child Pointer to the child widget to add.
 * @return Status code indicating success or failure.
 * @note The layout stores the child pointer and does not take ownership of it.
 */
int32_t fossil_fi_layout_add(fossil_fi_layout_t *layout, fossil_fi_widget_t *child);

/**
 * @brief Recompute child positions according to the layout rules.
 * @param layout Pointer to the layout to reflow.
 * @return void
 * @note Call this after changing layout bounds or child widgets.
 */
void fossil_fi_layout_reflow(fossil_fi_layout_t *layout);

/**
 * @brief Draw all children in a layout.
 * @param layout Pointer to the layout to draw.
 * @param screen Pointer to the screen that receives the layout output.
 * @return void
 * @note Child widgets are drawn in their current layout positions.
 */
void fossil_fi_layout_draw(fossil_fi_layout_t *layout, fossil_fi_screen_t *screen);

#ifdef __cplusplus
} /* extern "C" */

namespace fossil::fi {

    class Layout {
    public:
        /**
         * @brief Initialize a layout with the specified kind and bounds.
         * @param kind Layout kind to use.
         * @param x Horizontal position of the layout.
         * @param y Vertical position of the layout.
         * @param w Width of the layout.
         * @param h Height of the layout.
         * @return None.
         * @note Initialization status is not exposed by this constructor.
         */
        Layout(fossil_fi_layout_kind_t kind, int x, int y, int w, int h) {
            fossil_fi_layout_create(&layout_, kind, x, y, w, h);
        }

        /**
         * @brief Destroy the layout and release its resources.
         * @param None.
         * @return None.
         * @note Child widgets are not destroyed by this function.
         */
        ~Layout() { fossil_fi_layout_destroy(&layout_); }

        /**
         * @brief Disable copy construction.
         * @param other Layout to copy from.
         * @return None.
         * @note Layout instances cannot be copied.
         */
        Layout(const Layout&) = delete;

        /**
         * @brief Disable copy assignment.
         * @param other Layout to copy from.
         * @return Reference to this layout; assignment is unavailable.
         * @note Layout instances cannot be copied.
         */
        Layout& operator=(const Layout&) = delete;

        /**
         * @brief Add a child widget to the layout.
         * @param child Pointer to the child widget to add.
         * @return Status code indicating success or failure.
         * @note The layout stores the pointer without taking ownership.
         */
        int32_t add(fossil_fi_widget_t *child) {
            return fossil_fi_layout_add(&layout_, child);
        }

        /**
         * @brief Recompute child positions according to the layout rules.
         * @param None.
         * @return None.
         * @note Call this after changing layout bounds or child widgets.
         */
        void reflow() { fossil_fi_layout_reflow(&layout_); }

        /**
         * @brief Draw all children in the layout.
         * @param screen Screen that receives the layout output.
         * @return None.
         * @note Children are drawn in their current layout positions.
         */
        void draw(Screen& screen) { fossil_fi_layout_draw(&layout_, screen.handle()); }

        /**
         * @brief Get the underlying C layout handle.
         * @param None.
         * @return Pointer to the underlying layout.
         * @note The returned pointer is valid only while this object exists.
         */
        fossil_fi_layout_t* handle() { return &layout_; }

    private:
        fossil_fi_layout_t layout_{};
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_LAYOUT_H */
