#include "app.h"

static int count_kind(Catalog *cat, const char *kind) {
    int ids[MAX_OBJECTS];
    int n = 0;
    int i = 0;
    int count = 0;
    n = catalog_ids(cat, ids, MAX_OBJECTS);
    while (i < n) {
        int idx = catalog_find(cat, ids[i]);
        if (idx >= 0 && strcmp(cat->items[idx].kind, kind) == 0) {
            count += 1;
        }
        i += 1;
    }
    return count;
}

int median_magnitude(Catalog *cat, int *mean_out) {
    int ids[MAX_OBJECTS];
    int mags[MAX_OBJECTS];
    int n = 0;
    int i = 0;
    int j = 0;
    int mid = 0;
    long long total = 0;
    n = catalog_ids(cat, ids, MAX_OBJECTS);
    while (i < n) {
        int idx = catalog_find(cat, ids[i]);
        if (idx >= 0) {
            mags[i] = cat->items[idx].mag;
            total += cat->items[idx].mag;
        }
        i += 1;
    }
    if (n == 0) {
        *mean_out = 0;
        return 0;
    }
    i = 1;
    while (i < n) {
        int key = mags[i];
        j = i - 1;
        while (j >= 0 && mags[j] > key) {
            mags[j + 1] = mags[j];
            j -= 1;
        }
        mags[j + 1] = key;
        i += 1;
    }
    *mean_out = (int)(total / n);
    mid = n / 2;
    if (n % 2 == 1) {
        return mags[mid];
    }
    return (int)(((long long)mags[mid - 1] + mags[mid]) / 2);
}

static void brightest_id(Catalog *cat, char *buf, size_t cap) {
    int ids[MAX_OBJECTS];
    int n = 0;
    int i = 0;
    int best = -1;
    n = catalog_ids(cat, ids, MAX_OBJECTS);
    while (i < n) {
        int idx = catalog_find(cat, ids[i]);
        if (idx >= 0) {
            if (best < 0) {
                best = idx;
            } else if (cat->items[idx].mag < cat->items[best].mag) {
                best = idx;
            } else if (cat->items[idx].mag == cat->items[best].mag &&
                       cat->items[idx].id < cat->items[best].id) {
                best = idx;
            }
        }
        i += 1;
    }
    if (best < 0) {
        snprintf(buf, cap, "none");
    } else {
        snprintf(buf, cap, "%d", cat->items[best].id);
    }
}

void stats_line(Catalog *cat, char *buf, size_t cap) {
    int mean = 0;
    int median = 0;
    int count = 0;
    char best[32];
    median = median_magnitude(cat, &mean);
    brightest_id(cat, best, sizeof(best));
    count = catalog_count(cat);
    snprintf(buf, cap, "STATS count=%d star=%d planet=%d galaxy=%d nebula=%d mean=%d median=%d brightest=%s",
             count, count_kind(cat, "star"), count_kind(cat, "planet"),
             count_kind(cat, "galaxy"), count_kind(cat, "nebula"),
             mean, median, best);
}
