#include "app.h"

void history_init(History *history) {
    history->capacity = HISTORY_CAP;
    history->count = 0;
    history->frames = (Record *)malloc(sizeof(Record) * (size_t)history->capacity);
    if (history->frames == NULL) {
        history->capacity = 0;
    }
}

void history_free(History *history) {
    if (history->frames != NULL) {
        free(history->frames);
        history->frames = NULL;
    }
    history->count = 0;
    history->capacity = 0;
}

void history_record(History *history, const Record *rec) {
    if (history->capacity <= 0) {
        return;
    }
    if (history->count >= history->capacity) {
        for (int i = 1; i < history->count; i += 1) {
            history->frames[i - 1] = history->frames[i];
        }
        history->count -= 1;
    }
    history->frames[history->count] = *rec;
    history->count += 1;
}

int history_depth(const History *history) {
    return history->count;
}

static int revert_update(Store *store, const Record *rec) {
    Offer *offer = store_get(store, rec->id);
    if (offer == NULL || !rec->has_before) {
        return 0;
    }
    offer->base = rec->before.base;
    offer->ship = rec->before.ship;
    offer->coupon = rec->before.coupon;
    offer->stock = rec->before.stock;
    offer->rating = rec->before.rating;
    return 1;
}

static int revert_add(Store *store, const Record *rec) {
    if (store_get(store, rec->id) == NULL) {
        return 0;
    }
    store_remove(store, rec->id, NULL);
    return 1;
}

static int revert_delete(Store *store, const Record *rec) {
    if (store_get(store, rec->id) != NULL) {
        return 0;
    }
    if (!rec->has_before) {
        return 0;
    }
    if (store_full(store)) {
        return 0;
    }
    store_put(store, &rec->before);
    return 1;
}

int history_undo(History *history, Store *store, int count) {
    int applied = 0;
    int steps = 0;
    while (steps < count && history->count > 0) {
        Record rec = history->frames[history->count - 1];
        history->count -= 1;
        steps += 1;
        if (rec.kind == 2) {
            applied += revert_update(store, &rec);
        } else if (rec.kind == 1) {
            applied += revert_add(store, &rec);
        } else if (rec.kind == 3) {
            applied += revert_delete(store, &rec);
        }
    }
    return applied;
}
