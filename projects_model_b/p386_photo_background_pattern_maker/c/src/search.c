#include "common.h"

static int srch_compare(const void *left, const void *right) {
    const Canvas *a = *(const Canvas *const *)left;
    const Canvas *b = *(const Canvas *const *)right;
    int64_t score_a = dom_canvas_score(a);
    int64_t score_b = dom_canvas_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_filter(const Registry *registry, int low, int high,
                const Canvas **out, int max_items) {
    int count = 0;
    for (int idx = 0; idx < registry->count; idx += 1) {
        const Canvas *canvas = &registry->items[idx];
        if (canvas->tone >= low && canvas->tone <= high) {
            if (count < max_items) {
                out[count] = canvas;
            }
            count += 1;
        }
    }
    if (count > max_items) {
        count = max_items;
    }
    qsort((void *)out, (size_t)count, sizeof(const Canvas *), srch_compare);
    return count;
}

int srch_leaderboard(const Registry *registry, const Canvas **out, int limit) {
    if (registry->count == 0 || limit <= 0) {
        return 0;
    }
    const Canvas **temp = (const Canvas **)malloc(
        (size_t)registry->count * sizeof(const Canvas *));
    if (temp == NULL) {
        return 0;
    }
    int count = 0;
    for (int idx = 0; idx < registry->count; idx += 1) {
        if (registry->items[idx].has_pattern) {
            temp[count] = &registry->items[idx];
            count += 1;
        }
    }
    qsort((void *)temp, (size_t)count, sizeof(const Canvas *), srch_compare);
    int take = count < limit ? count : limit;
    for (int idx = 0; idx < take; idx += 1) {
        out[idx] = temp[idx];
    }
    free(temp);
    return take;
}

bool srch_matches_style(const Canvas *canvas, const char *style) {
    return canvas->has_pattern && strcmp(canvas->pattern.style, style) == 0;
}
