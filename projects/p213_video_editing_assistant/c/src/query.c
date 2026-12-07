#include "app.h"

static int id_compare(const void *left_pointer, const void *right_pointer) {
    const Item *left = (const Item *)left_pointer;
    const Item *right = (const Item *)right_pointer;
    return strcmp(left->id, right->id);
}

int list_clips(const Store *store, int min_score, Item *out, int out_cap) {
    if (out == NULL || out_cap < 1) {
        return 0;
    }
    int matches = 0;
    size_t i = 0;
    while (i < store->count) {
        const Item *item = store->items[i];
        if (score_of(item) >= min_score) {
            if (matches >= out_cap) {
                break;
            }
            out[matches] = *item;
            matches += 1;
        }
        i += 1;
    }
    if (matches > 1) {
        qsort(out, (size_t)matches, sizeof(Item), id_compare);
    }
    return matches;
}

void clip_row(const Item *item, char *out, size_t out_cap) {
    snprintf(out, out_cap, "%s %d %d %d %d %d %d %d", item->id,
             item->duration_ms, item->quality, item->cuts, item->cut_ms,
             item->transition_ms, item->boost, score_of(item));
}
