#include "app.h"

const char *add_element(Store *store, History *history, const Item *item) {
    if (store_has(store, item->id)) {
        return "EXISTS";
    }
    if (!store_put(store, item)) {
        return "CAPACITY";
    }
    history_record_add(history, item->id);
    return NULL;
}

const char *update_element(Store *store, History *history, const Item *item) {
    Item *old = store_get(store, item->id);
    if (old == NULL) {
        return "NOT_FOUND";
    }
    Item before = *old;
    history_record_update(history, &before);
    store_put(store, item);
    return NULL;
}

const char *delete_element(Store *store, History *history, const char *ident) {
    Item *old = store_get(store, ident);
    if (old == NULL) {
        return "NOT_FOUND";
    }
    Item before = *old;
    history_record_delete(history, &before);
    store_remove(store, ident);
    return NULL;
}
