#include "app.h"

void history_init(History *h) {
    size_t i = 0;
    h->count = 0;
    while (i < HISTORY_LIMIT) {
        store_init(&h->items[i]);
        i += 1;
    }
}

void history_push_owned(History *h, Store *snap) {
    size_t i;
    if (h->count == HISTORY_LIMIT) {
        store_free(&h->items[0]);
        for (i = 1; i < h->count; i += 1) {
            h->items[i - 1] = h->items[i];
        }
        h->count -= 1;
        store_init(&h->items[h->count]);
    }
    h->items[h->count] = *snap;
    h->count += 1;
    store_init(snap);
}

bool history_undo(History *h, Store *st) {
    if (h->count == 0) {
        return false;
    }
    h->count -= 1;
    Store snap = h->items[h->count];
    store_init(&h->items[h->count]);
    store_move(st, &snap);
    return true;
}
