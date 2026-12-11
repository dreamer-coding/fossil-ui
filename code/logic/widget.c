/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * widget.c — high-level widgets + migration helpers for fossil-io TUI bits
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/widget.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int32_t fossil_fi_widget_label_create(fossil_fi_widget_t *w,
                                      int x, int y, const char *text)
{
    if (!w) return -1;
    memset(w, 0, sizeof(*w));
    w->type = FOSSIL_FI_WIDGET_LABEL;
    w->x = x; w->y = y;
    w->visible = true; w->enabled = true;
    fossil_fi_style_reset(&w->style);
    if (text) {
        size_t len = strlen(text) + 1;
        w->data.label.text = (char *)malloc(len);
        if (w->data.label.text) memcpy(w->data.label.text, text, len);
        w->width = (int)strlen(text);
        w->height = 1;
    }
    return 0;
}

int32_t fossil_fi_widget_button_create(fossil_fi_widget_t *w,
                                       int x, int y, int width,
                                       const char *text)
{
    if (!w) return -1;
    memset(w, 0, sizeof(*w));
    w->type = FOSSIL_FI_WIDGET_BUTTON;
    w->x = x; w->y = y; w->width = width; w->height = 1;
    w->visible = true; w->enabled = true;
    fossil_fi_style_reset(&w->style);
    w->style.attrs |= FOSSIL_FI_ATTR_BOLD;
    if (text) {
        size_t len = strlen(text) + 1;
        w->data.button.text = (char *)malloc(len);
        if (w->data.button.text) memcpy(w->data.button.text, text, len);
    }
    return 0;
}

int32_t fossil_fi_widget_progress_create(fossil_fi_widget_t *w,
                                         int x, int y, int width,
                                         int max)
{
    if (!w || width < 3 || max <= 0) return -1;
    memset(w, 0, sizeof(*w));
    w->type = FOSSIL_FI_WIDGET_PROGRESS;
    w->x = x; w->y = y; w->width = width; w->height = 1;
    w->visible = true; w->enabled = true;
    fossil_fi_style_reset(&w->style);
    w->data.progress.max = max;
    w->data.progress.value = 0;
    return 0;
}

void fossil_fi_widget_destroy(fossil_fi_widget_t *w)
{
    if (!w) return;
    switch (w->type) {
        case FOSSIL_FI_WIDGET_LABEL:
            free(w->data.label.text);
            break;
        case FOSSIL_FI_WIDGET_BUTTON:
            free(w->data.button.text);
            break;
        case FOSSIL_FI_WIDGET_INPUT:
            free(w->data.input.buffer);
            break;
        case FOSSIL_FI_WIDGET_CHECKBOX:
            free(w->data.checkbox.text);
            break;
        case FOSSIL_FI_WIDGET_LIST:
        case FOSSIL_FI_WIDGET_MENU:
            /* caller owns items array for now */
            break;
        default:
            break;
    }
    memset(w, 0, sizeof(*w));
}

void fossil_fi_widget_draw(fossil_fi_widget_t *w, fossil_fi_screen_t *screen)
{
    if (!w || !screen || !w->visible) return;

    switch (w->type) {
        case FOSSIL_FI_WIDGET_LABEL:
            if (w->data.label.text)
                fossil_fi_screen_puts(screen, w->y, w->x,
                                      w->data.label.text, &w->style);
            break;
        case FOSSIL_FI_WIDGET_BUTTON: {
            char buf[128];
            const char *t = w->data.button.text ? w->data.button.text : "";
            snprintf(buf, sizeof(buf), "[ %.*s ]", w->width - 4, t);
            fossil_fi_screen_puts(screen, w->y, w->x, buf, &w->style);
            break;
        }
        case FOSSIL_FI_WIDGET_PROGRESS: {
            int filled = 0;
            if (w->data.progress.max > 0)
                filled = (w->data.progress.value * (w->width - 2)) / w->data.progress.max;
            if (filled < 0) filled = 0;
            if (filled > w->width - 2) filled = w->width - 2;

            fossil_fi_cell_t cell;
            cell.style = w->style;
            cell.codepoint = '[';
            fossil_fi_screen_put(screen, w->y, w->x, &cell);
            for (int i = 0; i < w->width - 2; ++i) {
                cell.codepoint = (uint32_t)(i < filled ? '#' : '-');
                fossil_fi_screen_put(screen, w->y, w->x + 1 + i, &cell);
            }
            cell.codepoint = ']';
            fossil_fi_screen_put(screen, w->y, w->x + w->width - 1, &cell);
            break;
        }
        default:
            break;
    }
}

bool fossil_fi_widget_handle_event(fossil_fi_widget_t *w,
                                   const fossil_fi_event_t *ev)
{
    if (!w || !ev || !w->enabled) return false;
    /* Skeleton: buttons consume ENTER when focused */
    if (w->type == FOSSIL_FI_WIDGET_BUTTON && w->focused &&
        ev->type == FOSSIL_FI_EVENT_KEY &&
        ev->data.key.key == FOSSIL_FI_KEY_ENTER) {
        w->data.button.pressed = true;
        return true;
    }
    return false;
}

/* Migration targets from fossil-io */
int fossil_fi_widget_display_menu(const char *prompt,
                                  const char *choices[],
                                  int num_choices)
{
    if (!choices || num_choices <= 0) return -1;
    if (prompt) printf("%s\n", prompt);
    for (int i = 0; i < num_choices; ++i)
        printf("  %d) %s\n", i + 1, choices[i] ? choices[i] : "");
    printf("Choice: ");
    fflush(stdout);
    int sel = 0;
    if (scanf("%d", &sel) != 1) return -1;
    if (sel < 1 || sel > num_choices) return -1;
    return sel - 1;
}

void fossil_fi_widget_show_progress(int progress)
{
    if (progress < 0) progress = 0;
    if (progress > 100) progress = 100;
    int bars = progress / 2;
    printf("\r[");
    for (int i = 0; i < 50; ++i)
        putchar(i < bars ? '#' : '-');
    printf("] %3d%%", progress);
    fflush(stdout);
    if (progress >= 100) putchar('\n');
}
