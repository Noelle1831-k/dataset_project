#include "app.h"

int in_bounds(long long value, long long lo, long long hi) {
    if (value < lo) {
        return 0;
    }
    if (value > hi) {
        return 0;
    }
    return 1;
}

int bounds_ok(long long lo, long long hi) {
    return lo <= hi;
}

int select_points(const Store *store, const char *metric, long long lo, long long hi,
                  Point *out, int max_out) {
    Point candidates[MAX_POINTS];
    int found = store_collect(store, metric, candidates, MAX_POINTS);
    int picked = 0;
    for (int i = 0; i < found; i += 1) {
        if (picked >= max_out) {
            break;
        }
        if (!in_bounds(candidates[i].value, lo, hi)) {
            continue;
        }
        out[picked] = candidates[i];
        picked += 1;
    }
    return picked;
}

static int compare_points(const void *left, const void *right) {
    const Point *a = (const Point *)left;
    const Point *b = (const Point *)right;
    if (a->value != b->value) {
        return a->value < b->value ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int range_scan(const Store *store, const char *metric, long long lo, long long hi,
               Point *out, int max_out) {
    int picked = select_points(store, metric, lo, hi, out, max_out);
    qsort(out, (size_t)picked, sizeof(Point), compare_points);
    return picked;
}
