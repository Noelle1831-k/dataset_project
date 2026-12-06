#include "app.h"

/* Deterministic top-K ranking with a three-part tie-break key. */

static int rank_cmp(const void *pa, const void *pb) {
    Trip *left = *(Trip **)pa;
    Trip *right = *(Trip **)pb;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->budget != right->budget) {
        return left->budget < right->budget ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int select_top(Store *store, int k, Trip **out, int max) {
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (count >= max) {
            break;
        }
        out[count] = &store->trips[i];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Trip *), rank_cmp);
    if (k < count) {
        return k;
    }
    return count;
}

void render_top(Store *store, int k) {
    Trip *rows[MAX_TRIPS];
    int count = select_top(store, k, rows, MAX_TRIPS);
    for (int i = 0; i < count; i += 1) {
        printf("RANK %d %s %d %lld\n", i + 1, rows[i]->id, rows[i]->score,
               rows[i]->budget);
    }
    printf("TOPN %d\n", count);
}
