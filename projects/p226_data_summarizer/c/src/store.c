#include "app.h"

Dataset *store_find(Store *store, const char *name) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].name, name) == 0) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

Dataset *store_create(Store *store, const char *name) {
    if (store->count >= MAX_DATASETS) {
        return NULL;
    }
    Dataset *dataset = &store->items[store->count];
    copy_str(dataset->name, name, sizeof(dataset->name));
    dataset->size = 0;
    dataset->next_id = 1;
    store->count += 1;
    return dataset;
}

int store_row_index(const Dataset *dataset, int rid) {
    int index = 0;
    while (index < dataset->size) {
        if (dataset->rows[index].rid == rid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool store_remove_at(Dataset *dataset, int index, Record *out) {
    if (index < 0 || index >= dataset->size) {
        return false;
    }
    *out = dataset->rows[index];
    int cursor = index;
    while (cursor + 1 < dataset->size) {
        dataset->rows[cursor] = dataset->rows[cursor + 1];
        cursor += 1;
    }
    dataset->size -= 1;
    return true;
}

void store_insert_at(Dataset *dataset, const Record *record, int index) {
    int at = index;
    if (at < 0 || at > dataset->size) {
        at = dataset->size;
    }
    if (dataset->size >= MAX_ROWS) {
        return;
    }
    int cursor = dataset->size;
    while (cursor > at) {
        dataset->rows[cursor] = dataset->rows[cursor - 1];
        cursor -= 1;
    }
    dataset->rows[at] = *record;
    dataset->size += 1;
}

int store_allocate(Dataset *dataset) {
    int rid = dataset->next_id;
    dataset->next_id += 1;
    return rid;
}
