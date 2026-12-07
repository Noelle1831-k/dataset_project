#include "app.h"

void dataset_init(Dataset *ds) {
    ds->count = 0;
    ds->capacity = CAPACITY;
    ds->version = 0;
    memset(ds->ids, 0, sizeof(ds->ids));
    memset(ds->values, 0, sizeof(ds->values));
}

int ds_count(const Dataset *ds) {
    return ds->count;
}

int ds_index(const Dataset *ds, const char *id) {
    int index = 0;
    while (index < ds->count) {
        if (strcmp(ds->ids[index], id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int ds_get(const Dataset *ds, const char *id, int *out) {
    int slot = ds_index(ds, id);
    if (slot < 0) {
        return 0;
    }
    *out = ds->values[slot];
    return 1;
}

void ds_put(Dataset *ds, const char *id, int value) {
    int slot = ds_index(ds, id);
    if (slot >= 0) {
        ds->values[slot] = value;
        return;
    }
    if (ds->count >= ds->capacity) {
        return;
    }
    memcpy(ds->ids[ds->count], id, ID_BUF);
    ds->values[ds->count] = value;
    ds->count += 1;
}

void ds_remove(Dataset *ds, const char *id) {
    int slot = ds_index(ds, id);
    if (slot < 0) {
        return;
    }
    int last = ds->count - 1;
    if (slot != last) {
        memcpy(ds->ids[slot], ds->ids[last], ID_BUF);
        ds->values[slot] = ds->values[last];
    }
    ds->count = last;
}

int ds_can_insert(const Dataset *ds, int extra) {
    return ds->count + extra <= ds->capacity;
}

void ds_touch(Dataset *ds) {
    ds->version += 1;
}
