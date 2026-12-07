#include "app.h"

void store_init(Store *st)
{
    st->items = NULL;
    st->count = 0;
    st->cap = 0;
}

void store_free(Store *st)
{
    int i = 0;
    while (i < st->count) {
        free(st->items[i].points);
        i += 1;
    }
    free(st->items);
    store_init(st);
}

Series *store_find(Store *st, const char *id)
{
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->items[i].id, id) == 0) {
            return &st->items[i];
        }
        i += 1;
    }
    return NULL;
}

static int store_reserve(Store *st)
{
    if (st->count < st->cap) {
        return 1;
    }
    int next = st->cap == 0 ? 4 : st->cap * 2;
    Series *grown = (Series *)realloc(st->items, (size_t)next * sizeof(Series));
    if (grown == NULL) {
        return 0;
    }
    st->items = grown;
    st->cap = next;
    return 1;
}

int store_create_series(Store *st, const char *id, const char *label)
{
    if (store_find(st, id) != NULL) {
        return 0;
    }
    if (st->count >= MAX_SERIES) {
        return 0;
    }
    if (!store_reserve(st)) {
        return 0;
    }
    Series *sr = &st->items[st->count];
    memset(sr, 0, sizeof(Series));
    strncpy(sr->id, id, ID_CAP - 1);
    sr->id[ID_CAP - 1] = '\0';
    strncpy(sr->label, label, LABEL_CAP - 1);
    sr->label[LABEL_CAP - 1] = '\0';
    st->count += 1;
    return 1;
}

int point_find(const Series *sr, int x)
{
    int i = 0;
    while (i < sr->count) {
        if (sr->points[i].x == x) {
            return i;
        }
        i += 1;
    }
    return -1;
}

static int points_reserve(Series *sr)
{
    if (sr->count < sr->cap) {
        return 1;
    }
    int next = sr->cap == 0 ? 8 : sr->cap * 2;
    if (next > MAX_POINTS) {
        next = MAX_POINTS;
    }
    Point *grown = (Point *)realloc(sr->points, (size_t)next * sizeof(Point));
    if (grown == NULL) {
        return 0;
    }
    sr->points = grown;
    sr->cap = next;
    return 1;
}

int point_set(Store *st, const char *id, int x, int y)
{
    Series *sr = store_find(st, id);
    if (sr == NULL) {
        return 0;
    }
    int at = point_find(sr, x);
    if (at >= 0) {
        sr->points[at].y = y;
        return 1;
    }
    if (sr->count >= MAX_POINTS) {
        return -1;
    }
    if (!points_reserve(sr)) {
        return -1;
    }
    sr->points[sr->count].x = x;
    sr->points[sr->count].y = y;
    sr->count += 1;
    return 1;
}

int point_drop(Store *st, const char *id, int x)
{
    Series *sr = store_find(st, id);
    if (sr == NULL) {
        return 0;
    }
    int at = point_find(sr, x);
    if (at < 0) {
        return -1;
    }
    int last = sr->count - 1;
    if (at != last) {
        sr->points[at] = sr->points[last];
    }
    sr->count = last;
    return 1;
}

static int point_cmp(const void *left, const void *right)
{
    const Point *a = (const Point *)left;
    const Point *b = (const Point *)right;
    if (a->x < b->x) {
        return -1;
    }
    if (a->x > b->x) {
        return 1;
    }
    return 0;
}

int series_sorted(const Series *sr, Point **out)
{
    *out = NULL;
    if (sr->count == 0) {
        return 0;
    }
    Point *copy = (Point *)malloc((size_t)sr->count * sizeof(Point));
    if (copy == NULL) {
        return 0;
    }
    int i = 0;
    while (i < sr->count) {
        copy[i] = sr->points[i];
        i += 1;
    }
    qsort(copy, (size_t)sr->count, sizeof(Point), point_cmp);
    *out = copy;
    return sr->count;
}

int series_count(const Series *sr)
{
    return sr->count;
}

void store_ids_sorted(const Store *st, Series **out)
{
    int i = 0;
    while (i < st->count) {
        out[i] = (Series *)&st->items[i];
        i += 1;
    }
    int n = st->count;
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int pos = gap; pos < n; pos += 1) {
            Series *key = out[pos];
            int hole = pos;
            while (hole >= gap && strcmp(out[hole - gap]->id, key->id) > 0) {
                out[hole] = out[hole - gap];
                hole -= gap;
            }
            out[hole] = key;
        }
    }
}

void store_clone(Store *dst, const Store *src)
{
    store_init(dst);
    int i = 0;
    while (i < src->count) {
        const Series *sr = &src->items[i];
        if (!store_reserve(dst)) {
            break;
        }
        Series *copy = &dst->items[dst->count];
        memset(copy, 0, sizeof(Series));
        memcpy(copy->id, sr->id, sizeof(copy->id));
        memcpy(copy->label, sr->label, sizeof(copy->label));
        if (sr->count > 0) {
            Point *points = (Point *)malloc((size_t)sr->count * sizeof(Point));
            if (points == NULL) {
                break;
            }
            memcpy(points, sr->points, (size_t)sr->count * sizeof(Point));
            copy->points = points;
            copy->count = sr->count;
            copy->cap = sr->count;
        }
        dst->count += 1;
        i += 1;
    }
}
