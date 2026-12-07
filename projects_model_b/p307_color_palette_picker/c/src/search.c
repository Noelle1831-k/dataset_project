#include "common.h"

static int compare_color(const void *left, const void *right) {
    const Color *a = (const Color *)left;
    const Color *b = (const Color *)right;
    if (a->weight != b->weight) {
        return a->weight > b->weight ? -1 : 1;
    }
    if (a->lum != b->lum) {
        return a->lum > b->lum ? -1 : 1;
    }
    return strcmp(a->hex, b->hex);
}

static void sort_colors(ColorList *list) {
    if (list->count > 1) {
        qsort(list->items, (size_t)list->count, sizeof(Color), compare_color);
    }
}

void srch_filter(const ColorList *list, int64_t minimum, int64_t bucket,
                 ColorList *out) {
    out->count = 0;
    for (int i = 0; i < list->count; i++) {
        const Color *color = &list->items[i];
        if (color->weight < minimum) {
            continue;
        }
        if (bucket >= 0 && color->bucket != bucket) {
            continue;
        }
        out->items[out->count] = *color;
        out->count++;
    }
    sort_colors(out);
}

void srch_top(const ColorList *list, int64_t count, ColorList *out) {
    ColorList ordered;
    ordered.count = list->count;
    for (int i = 0; i < list->count; i++) {
        ordered.items[i] = list->items[i];
    }
    sort_colors(&ordered);
    out->count = 0;
    int wanted = count > list->count ? list->count : (int)count;
    for (int i = 0; i < wanted; i++) {
        out->items[i] = ordered.items[i];
        out->count++;
    }
}
