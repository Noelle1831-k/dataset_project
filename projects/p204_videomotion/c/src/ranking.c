#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Event *a = (const Event *)left;
    const Event *b = (const Event *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->end != b->end) {
        return a->end < b->end ? -1 : 1;
    }
    if (a->ident != b->ident) {
        return a->ident < b->ident ? -1 : 1;
    }
    return 0;
}

int ranking_top(Store *store, int limit, Event *out) {
    Event all[MAX_EVENTS];
    int count = store_collect(store, all);
    qsort(all, (size_t)count, sizeof(Event), compare_rank);
    int selected = 0;
    while (selected < count && selected < limit) {
        out[selected] = all[selected];
        selected += 1;
    }
    return selected;
}

int ranking_position(Store *store, int ident) {
    Event all[MAX_EVENTS];
    int count = store_collect(store, all);
    qsort(all, (size_t)count, sizeof(Event), compare_rank);
    int index = 0;
    while (index < count) {
        if (all[index].ident == ident) {
            return index + 1;
        }
        index += 1;
    }
    return 0;
}
