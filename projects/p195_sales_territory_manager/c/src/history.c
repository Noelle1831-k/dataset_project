#include "app.h"

void hist_init(History *h) {
    h->items = NULL;
    h->count = 0;
    h->cap = 0;
}

void hist_free(History *h) {
    int i;
    for (i = 0; i < h->count; i += 1) {
        snapshot_free(&h->items[i]);
    }
    free(h->items);
    hist_init(h);
}

int hist_push(History *h, const Snapshot *snap) {
    if (h->count >= h->cap) {
        int cap = h->cap == 0 ? 16 : h->cap * 2;
        Snapshot *next = (Snapshot *)realloc(h->items, sizeof(Snapshot) * (size_t)cap);
        if (next == NULL) {
            return 0;
        }
        h->items = next;
        h->cap = cap;
    }
    h->items[h->count] = *snap;
    h->count += 1;
    while (h->count > HISTORY_LIMIT) {
        int i;
        snapshot_free(&h->items[0]);
        for (i = 0; i + 1 < h->count; i += 1) {
            h->items[i] = h->items[i + 1];
        }
        h->count -= 1;
    }
    return 1;
}

int hist_undo(History *h, Store *st, long long count, long long *replayed) {
    int target;
    Snapshot hold;
    int i;
    if (count <= 0 || count > (long long)h->count) {
        return 0;
    }
    target = h->count - (int)count;
    hold = h->items[target];
    for (i = target + 1; i < h->count; i += 1) {
        snapshot_free(&h->items[i]);
    }
    h->count = target;
    if (!store_restore(st, &hold)) {
        snapshot_free(&hold);
        return 0;
    }
    snapshot_free(&hold);
    *replayed = count;
    return 1;
}
