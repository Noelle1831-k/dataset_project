#include "app.h"

static int by_mag_then_id(const void *left, const void *right) {
    const Star *a = (const Star *)left;
    const Star *b = (const Star *)right;
    if (a->mag != b->mag) {
        if (a->mag < b->mag) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->sid, b->sid);
}

Stats summarize(Store *store, const char *cons) {
    Stats stats;
    int total = 0;
    int i = 0;
    long long sum = 0;
    Star *rows = (Star *)malloc(sizeof(Star) * (size_t)(store->count > 0 ? store->count : 1));
    memset(&stats, 0, sizeof(Stats));
    if (rows == NULL) {
        copy_text(stats.brightest, sizeof(stats.brightest), "-");
        copy_text(stats.faintest, sizeof(stats.faintest), "-");
        return stats;
    }
    while (i < store->count) {
        const Star *star = &store->stars[i];
        i += 1;
        if (strcmp(cons, "*") != 0 && strcmp(star->cons, cons) != 0) {
            continue;
        }
        rows[total] = *star;
        total += 1;
        sum += star->mag;
    }
    stats.count = (long long)total;
    stats.total = sum;
    stats.mean = total > 0 ? sum / (long long)total : 0LL;
    if (total > 0) {
        qsort(rows, (size_t)total, sizeof(Star), by_mag_then_id);
        stats.median = rows[(total - 1) / 2].mag;
    } else {
        stats.median = 0LL;
    }
    const Star *bright = NULL;
    const Star *faint = NULL;
    for (i = 0; i < total; i += 1) {
        const Star *star = &rows[i];
        if (bright == NULL) {
            bright = star;
        } else if (star->mag > bright->mag) {
            bright = star;
        } else if (star->mag == bright->mag && strcmp(star->sid, bright->sid) < 0) {
            bright = star;
        }
        if (faint == NULL) {
            faint = star;
        } else if (star->mag < faint->mag) {
            faint = star;
        } else if (star->mag == faint->mag && strcmp(star->sid, faint->sid) < 0) {
            faint = star;
        }
    }
    if (bright == NULL) {
        copy_text(stats.brightest, sizeof(stats.brightest), "-");
        copy_text(stats.faintest, sizeof(stats.faintest), "-");
    } else {
        copy_text(stats.brightest, sizeof(stats.brightest), bright->sid);
        copy_text(stats.faintest, sizeof(stats.faintest), faint->sid);
    }
    free(rows);
    return stats;
}
