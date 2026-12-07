#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    for (int index = 0; index < MAX_DATASETS; index += 1) {
        store->datasets[index].total = 0;
        store->datasets[index].ds_id[0] = '\0';
    }
}

Dataset *store_get(Store *store, const char *ds_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->datasets[index].ds_id, ds_id) == 0) {
            return &store->datasets[index];
        }
    }
    return NULL;
}

int store_count(const Store *store) {
    return store->count;
}

int store_can_create(const Store *store) {
    return store->count < MAX_DATASETS;
}

Dataset *store_create(Store *store, const char *ds_id) {
    if (!store_can_create(store)) {
        return NULL;
    }
    Dataset *dataset = &store->datasets[store->count];
    strcpy(dataset->ds_id, ds_id);
    dataset->total = 0;
    store->count += 1;
    return dataset;
}

void store_remove(Store *store, const char *ds_id) {
    int position = -1;
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->datasets[index].ds_id, ds_id) == 0) {
            position = index;
            break;
        }
    }
    if (position < 0) {
        return;
    }
    for (int index = position; index + 1 < store->count; index += 1) {
        store->datasets[index] = store->datasets[index + 1];
    }
    store->count -= 1;
}

int store_collect_sorted(Store *store, Dataset **out) {
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        out[count] = &store->datasets[index];
        count += 1;
    }
    for (int index = 1; index < count; index += 1) {
        Dataset *key = out[index];
        int slot = index - 1;
        while (slot >= 0 && strcmp(out[slot]->ds_id, key->ds_id) > 0) {
            out[slot + 1] = out[slot];
            slot -= 1;
        }
        out[slot + 1] = key;
    }
    return count;
}
