#include "app.h"

static int ll_compare(const void *a, const void *b) {
    long long left = *(const long long *)a;
    long long right = *(const long long *)b;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

long long signed_floor_mean(const long long *values, int n) {
    if (n == 0) {
        return 0;
    }
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        total += values[i];
    }
    if (total < 0) {
        long long mag = total < 0 ? -total : total;
        return -(mag / (long long)n);
    }
    return total / (long long)n;
}

long long signed_floor_pair(long long a, long long b) {
    long long total = a + b;
    if (total < 0) {
        long long mag = total < 0 ? -total : total;
        return -(mag / 2);
    }
    return total / 2;
}

long long median_of(const long long *values, int n) {
    if (n == 0) {
        return 0;
    }
    long long *copy = (long long *)malloc((size_t)n * sizeof(long long));
    if (copy == NULL) {
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        copy[i] = values[i];
    }
    qsort(copy, (size_t)n, sizeof(long long), ll_compare);
    int mid = n / 2;
    long long result = copy[mid];
    if (n % 2 == 0) {
        result = signed_floor_pair(copy[mid - 1], copy[mid]);
    }
    free(copy);
    return result;
}

Stats summarize(const Store *store) {
    Stats stats;
    memset(&stats, 0, sizeof(Stats));
    stats.n = store->count;
    if (stats.n == 0) {
        return stats;
    }
    long long *pixels = (long long *)malloc((size_t)stats.n * sizeof(long long));
    long long *brights = (long long *)malloc((size_t)stats.n * sizeof(long long));
    long long *contrasts = (long long *)malloc((size_t)stats.n * sizeof(long long));
    if (pixels == NULL || brights == NULL || contrasts == NULL) {
        free(pixels);
        free(brights);
        free(contrasts);
        stats.n = 0;
        return stats;
    }
    for (int i = 0; i < store->count; ++i) {
        stats.total_w += store->items[i].w;
        stats.total_h += store->items[i].h;
        pixels[i] = store->items[i].pixels;
        brights[i] = store->items[i].bright;
        contrasts[i] = store->items[i].contrast;
    }
    stats.max_pixels = pixels[0];
    stats.min_pixels = pixels[0];
    for (int i = 1; i < store->count; ++i) {
        if (pixels[i] > stats.max_pixels) {
            stats.max_pixels = pixels[i];
        }
        if (pixels[i] < stats.min_pixels) {
            stats.min_pixels = pixels[i];
        }
    }
    stats.mean_pixels = signed_floor_mean(pixels, store->count);
    stats.median_pixels = median_of(pixels, store->count);
    stats.mean_bright = signed_floor_mean(brights, store->count);
    stats.mean_contrast = signed_floor_mean(contrasts, store->count);
    free(pixels);
    free(brights);
    free(contrasts);
    return stats;
}

void stats_print(const Store *store) {
    Stats stats = summarize(store);
    printf("STATS %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",
           stats.n, stats.total_w, stats.total_h, stats.mean_pixels,
           stats.median_pixels, stats.max_pixels, stats.min_pixels,
           stats.mean_bright, stats.mean_contrast);
}

void band_counts(const Store *store, long long *out) {
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    for (int i = 0; i < store->count; ++i) {
        long long pixels = store->items[i].pixels;
        if (pixels < 1000) {
            out[0] += 1;
        } else if (pixels < 100000) {
            out[1] += 1;
        } else {
            out[2] += 1;
        }
    }
}
