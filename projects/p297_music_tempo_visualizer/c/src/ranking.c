#include "app.h"

static int compare_rows(const void *left_ptr, const void *right_ptr) {
    const Row *left = (const Row *)left_ptr;
    const Row *right = (const Row *)right_ptr;
    if (left->delta != right->delta) {
        return left->delta > right->delta ? -1 : 1;
    }
    if (left->avg != right->avg) {
        return left->avg > right->avg ? -1 : 1;
    }
    return strcmp(left->tid, right->tid);
}

static void fill_row(Row *row, const Track *track) {
    memset(row, 0, sizeof(Row));
    strncpy(row->tid, track->tid, MAX_ID);
    row->tid[MAX_ID] = '\0';
    row->count = track->count;
    long long total = 0;
    long long delta = 0;
    int i = 0;
    while (i < track->count) {
        int bpm = track->samples[i].bpm;
        total += bpm;
        if (i > 0) {
            long long diff = bpm - track->samples[i - 1].bpm;
            if (diff < 0) {
                diff = -diff;
            }
            delta += diff;
        }
        i += 1;
    }
    row->delta = delta;
    if (track->count == 0) {
        row->avg = track->base;
    } else {
        row->avg = total / (long long)track->count;
    }
}

bool format_rank(Store *store, int k, char *out, size_t cap) {
    Row *rows = NULL;
    if (store->count > 0) {
        rows = (Row *)malloc(sizeof(Row) * (size_t)store->count);
        if (rows == NULL) {
            return false;
        }
    }
    int i = 0;
    while (i < store->count) {
        fill_row(&rows[i], &store->items[i]);
        i += 1;
    }
    if (store->count > 1) {
        qsort(rows, (size_t)store->count, sizeof(Row), compare_rows);
    }
    int shown = k < store->count ? k : store->count;
    size_t used = (size_t)snprintf(out, cap, "RANK %d %d", k, shown);
    i = 0;
    while (i < shown && used < cap) {
        int wrote = snprintf(out + used, cap - used, "\n#%d %s %lld %lld %d",
                             i + 1, rows[i].tid, rows[i].delta, rows[i].avg, rows[i].count);
        if (wrote < 0) {
            break;
        }
        used += (size_t)wrote;
        i += 1;
    }
    free(rows);
    return true;
}
