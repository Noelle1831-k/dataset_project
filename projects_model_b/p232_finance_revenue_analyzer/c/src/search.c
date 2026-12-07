#include "common.h"

int srch_compare(const void *left, const void *right)
{
    const Source *a = (const Source *)left;
    const Source *b = (const Source *)right;
    if (a->revenue > b->revenue) {
        return -1;
    }
    if (a->revenue < b->revenue) {
        return 1;
    }
    return strcmp(a->id, b->id);
}

int srch_filter(const Source *items, int count, const char *category,
                bool use_category, int64_t low, int64_t high,
                Source *out, int capacity)
{
    int found = 0;
    for (int i = 0; i < count; ++i) {
        if (items[i].revenue < low || items[i].revenue > high) {
            continue;
        }
        if (use_category && strcmp(items[i].category, category) != 0) {
            continue;
        }
        if (found >= capacity) {
            break;
        }
        dom_clone(&out[found], &items[i]);
        ++found;
    }
    qsort(out, (size_t)found, sizeof(Source), srch_compare);
    return found;
}

int srch_best(const Source *items, int count)
{
    int best = -1;
    for (int i = 0; i < count; ++i) {
        if (best < 0 || items[i].revenue > items[best].revenue ||
            (items[i].revenue == items[best].revenue &&
             strcmp(items[i].id, items[best].id) < 0)) {
            best = i;
        }
    }
    return best;
}
