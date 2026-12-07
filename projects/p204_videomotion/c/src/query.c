#include "app.h"

bool query_overlaps(const Event *event, int low, int high) {
    return event->start < high && event->end > low;
}

static int compare_time(const void *left, const void *right) {
    const Event *a = (const Event *)left;
    const Event *b = (const Event *)right;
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

int query_range(Store *store, int low, int high, Event *out) {
    Event all[MAX_EVENTS];
    int count = store_collect(store, all);
    int selected = 0;
    int index = 0;
    while (index < count) {
        if (query_overlaps(&all[index], low, high)) {
            out[selected] = all[index];
            selected += 1;
        }
        index += 1;
    }
    qsort(out, (size_t)selected, sizeof(Event), compare_time);
    return selected;
}

int query_covering_span(const Event *events, int count) {
    if (count <= 0) {
        return 0;
    }
    Event ordered[MAX_EVENTS];
    int index = 0;
    while (index < count) {
        ordered[index] = events[index];
        index += 1;
    }
    qsort(ordered, (size_t)count, sizeof(Event), compare_time);
    int total = 0;
    int left = ordered[0].start;
    int right = ordered[0].end;
    index = 1;
    while (index < count) {
        if (ordered[index].start <= right) {
            if (ordered[index].end > right) {
                right = ordered[index].end;
            }
        } else {
            total += right - left;
            left = ordered[index].start;
            right = ordered[index].end;
        }
        index += 1;
    }
    total += right - left;
    return total;
}
