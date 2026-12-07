#include "app.h"

int lower_bound(const Point *pts, int n, int target)
{
    int left = 0;
    int right = n;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (pts[mid].x < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

int query_list(const Store *st, Series **out)
{
    store_ids_sorted(st, out);
    return st->count;
}

int query_range(const Store *st, const char *id, int lo, int hi, Point **out)
{
    *out = NULL;
    Series *sr = store_find((Store *)st, id);
    if (sr == NULL) {
        return -1;
    }
    Point *pts = NULL;
    int n = series_sorted(sr, &pts);
    if (n == 0) {
        free(pts);
        return 0;
    }
    int left = lower_bound(pts, n, lo);
    int right = lower_bound(pts, n, hi + 1);
    int keep = right - left;
    if (keep <= 0) {
        free(pts);
        return 0;
    }
    for (int i = 0; i < keep; i += 1) {
        pts[i] = pts[left + i];
    }
    *out = pts;
    return keep;
}
