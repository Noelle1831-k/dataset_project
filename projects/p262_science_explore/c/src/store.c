#include "app.h"

Item *find_item(Store *store, const char *ident) {
    for (int i = 0; i < store->item_count; ++i) {
        if (strcmp(store->items[i].id, ident) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

int add_item(Store *store, const Item *item) {
    if (find_item(store, item->id) != NULL) {
        return 0;
    }
    if (store->item_count >= MAX_ITEMS) {
        return 0;
    }
    store->items[store->item_count] = *item;
    store->item_count += 1;
    return 1;
}

int remove_item(Store *store, const char *ident) {
    for (int i = 0; i < store->item_count; ++i) {
        if (strcmp(store->items[i].id, ident) == 0) {
            for (int j = i; j + 1 < store->item_count; ++j) {
                store->items[j] = store->items[j + 1];
            }
            store->item_count -= 1;
            return 1;
        }
    }
    return 0;
}
