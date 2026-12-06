#include "app.h"

static int cmp_top(const void *pa, const void *pb) {
    const Entry *left = (const Entry *)pa;
    const Entry *right = (const Entry *)pb;
    if (left->minutes != right->minutes) {
        return right->minutes - left->minutes;
    }
    int order = strcmp(left->category, right->category);
    if (order != 0) {
        return order;
    }
    return strcmp(left->entry_id, right->entry_id);
}

int ranking_top(Store *store, int limit, const char *category, int has_filter, Entry *out) {
    int total = store_entries_by_id(store, out);
    int keep = 0;
    for (int index = 0; index < total; index += 1) {
        if (has_filter && strcmp(out[index].category, category) != 0) {
            continue;
        }
        if (keep != index) {
            out[keep] = out[index];
        }
        keep += 1;
    }
    qsort(out, (size_t)keep, sizeof(Entry), cmp_top);
    if (limit <= 0) {
        return 0;
    }
    if (keep > limit) {
        keep = limit;
    }
    return keep;
}
