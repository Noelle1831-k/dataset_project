/* Aggregate layout statistics with exact integer arithmetic. */

#include "app.h"

int analytics_areas(const Store *st, long long *out, int max) {
    Tile tiles[TILE_MAX];
    int n = store_all(st, tiles, TILE_MAX);
    int count = 0;
    int i = 0;
    while (i < n && count < max) {
        out[count] = (long long)tiles[i].w * tiles[i].h;
        count += 1;
        i += 1;
    }
    return count;
}

static int area_cmp(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long analytics_median(const long long *areas, int count) {
    if (count <= 0) {
        return 0;
    }
    return areas[(count - 1) / 2];
}

long long analytics_coverage(long long total, int cw, int ch) {
    long long canvas = (long long)cw * ch;
    if (canvas <= 0) {
        return 0;
    }
    return (total * 10000) / canvas;
}

void analytics_stats(const Store *st) {
    long long areas[TILE_MAX];
    int count = analytics_areas(st, areas, TILE_MAX);
    long long total = 0;
    long long mean = 0;
    long long median = 0;
    long long biggest = 0;
    long long smallest = 0;
    long long cov = 0;
    int i = 0;
    if (count == 0) {
        printf("STATS 0 0 0 0 0 0 0\n");
        return;
    }
    qsort(areas, (size_t)count, sizeof(long long), area_cmp);
    while (i < count) {
        total += areas[i];
        i += 1;
    }
    mean = total / (long long)count;
    median = analytics_median(areas, count);
    biggest = areas[count - 1];
    smallest = areas[0];
    cov = analytics_coverage(total, st->cw, st->ch);
    printf("STATS %d %lld %lld %lld %lld %lld %lld\n", count, total, mean,
           median, biggest, smallest, cov);
}

void analytics_histogram(const Store *st, long long bucket) {
    long long keys[TILE_MAX];
    long long counts[TILE_MAX];
    int used = 0;
    int i = 0;
    int j = 0;
    if (bucket < 1) {
        printf("HIST 0\n");
        return;
    }
    while (i < st->count) {
        long long area = (long long)st->tiles[i].w * st->tiles[i].h;
        long long key = area / bucket;
        int pos = -1;
        j = 0;
        while (j < used) {
            if (keys[j] == key) {
                pos = j;
                break;
            }
            j += 1;
        }
        if (pos >= 0) {
            counts[pos] += 1;
        } else {
            keys[used] = key;
            counts[used] = 1;
            used += 1;
        }
        i += 1;
    }
    i = 1;
    while (i < used) {
        long long key = keys[i];
        long long cnt = counts[i];
        j = i - 1;
        while (j >= 0 && keys[j] > key) {
            keys[j + 1] = keys[j];
            counts[j + 1] = counts[j];
            j -= 1;
        }
        keys[j + 1] = key;
        counts[j + 1] = cnt;
        i += 1;
    }
    printf("HIST %d\n", used);
    i = 0;
    while (i < used) {
        printf("%lld %lld\n", keys[i], counts[i]);
        i += 1;
    }
}

long long analytics_outer_total(const Store *st) {
    long long total = 0;
    int i = 0;
    while (i < st->count) {
        total += tile_outer_area(&st->tiles[i]);
        i += 1;
    }
    return total;
}
