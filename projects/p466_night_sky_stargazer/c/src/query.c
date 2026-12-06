#include "app.h"

static int by_brightness(const void *left, const void *right) {
    const Star *a = (const Star *)left;
    const Star *b = (const Star *)right;
    if (a->mag != b->mag) {
        if (a->mag > b->mag) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->sid, b->sid);
}

int list_range(Store *store, const char *cons, long long low, long long high,
               Star *out) {
    int total = 0;
    int i = 0;
    while (i < store->count) {
        const Star *star = &store->stars[i];
        i += 1;
        if (strcmp(cons, "*") != 0 && strcmp(star->cons, cons) != 0) {
            continue;
        }
        if (star->mag < low || star->mag > high) {
            continue;
        }
        out[total] = *star;
        total += 1;
    }
    qsort(out, (size_t)total, sizeof(Star), by_brightness);
    return total;
}

long long zoom_box(Store *store, long long ra0, long long ra1,
                   long long dec0, long long dec1, char *label) {
    long long hits = 0;
    const Star *best = NULL;
    int i = 0;
    while (i < store->count) {
        const Star *star = &store->stars[i];
        i += 1;
        if (star->ra < ra0 || star->ra > ra1) {
            continue;
        }
        if (star->dec < dec0 || star->dec > dec1) {
            continue;
        }
        hits += 1;
        if (best == NULL) {
            best = star;
            continue;
        }
        if (star->mag > best->mag) {
            best = star;
        } else if (star->mag == best->mag && strcmp(star->sid, best->sid) < 0) {
            best = star;
        }
    }
    if (best == NULL) {
        copy_text(label, SK_ID_MAX + 1, "-");
    } else {
        copy_text(label, SK_ID_MAX + 1, best->sid);
    }
    return hits;
}
