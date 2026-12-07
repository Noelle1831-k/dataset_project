#include "app.h"

ClassRec *store_get(Store *store, const char *id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].id, id) == 0) {
            return &store->items[index];
        }
    }
    return NULL;
}

int store_put(Store *store, const ClassRec *rec) {
    for (int index = 0; index < store->count; index += 1) {
        int cmp = strcmp(store->items[index].id, rec->id);
        if (cmp == 0) {
            store->items[index] = *rec;
            return 1;
        }
        if (cmp > 0) {
            if (store->count >= MAX_CLASSES) { return -1; }
            memmove(&store->items[index + 1], &store->items[index],
                    (size_t)(store->count - index) * sizeof(ClassRec));
            store->items[index] = *rec;
            store->count += 1;
            return 0;
        }
    }
    if (store->count >= MAX_CLASSES) { return -1; }
    store->items[store->count] = *rec;
    store->count += 1;
    return 0;
}

int store_remove(Store *store, const char *id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].id, id) == 0) {
            memmove(&store->items[index], &store->items[index + 1],
                    (size_t)(store->count - index - 1) * sizeof(ClassRec));
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}
