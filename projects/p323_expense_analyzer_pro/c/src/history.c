#include "app.h"

#include <stddef.h>

void history_push(Store *store, const Record *record) {
    int index = 0;
    if (store->history_count >= HISTORY_LIMIT) {
        while (index + 1 < store->history_count) {
            store->history[index] = store->history[index + 1];
            index += 1;
        }
        store->history_count -= 1;
    }
    store->history[store->history_count] = *record;
    store->history_count += 1;
}

int history_pop(Store *store, Record *out) {
    if (store->history_count == 0) {
        return 0;
    }
    *out = store->history[store->history_count - 1];
    store->history_count -= 1;
    return 1;
}

void apply_inverse(Store *store, const Record *record) {
    if (strcmp(record->kind, "ADD") == 0) {
        store_remove(store, record->id);
        return;
    }
    if (strcmp(record->kind, "UPDATE") == 0) {
        store_put(store, record->id, record->cat, record->amount, record->date);
        return;
    }
    if (strcmp(record->kind, "DEL") == 0) {
        store_put(store, record->id, record->cat, record->amount, record->date);
        return;
    }
    if (record->had) {
        store_set_budget(store, record->cat, record->prev);
    } else {
        store_drop_budget(store, record->cat);
    }
}
