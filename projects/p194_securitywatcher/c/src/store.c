#include "app.h"

static void copy_field(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

static bool store_grow(Store *store) {
    int cap = store->capacity == 0 ? 8 : store->capacity * 2;
    Item **next = (Item **)realloc(store->items, sizeof(Item *) * (size_t)cap);
    if (next == NULL) {
        return false;
    }
    store->items = next;
    store->capacity = cap;
    return true;
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    for (int i = 0; i < store->count; i += 1) {
        free(store->items[i]);
    }
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

Item *store_find(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i]->id, id) == 0) {
            return store->items[i];
        }
    }
    return NULL;
}

Item *store_insert(Store *store, const char *id, const char *kind, int risk,
                   const char *name) {
    if (store->count >= store->capacity && !store_grow(store)) {
        return NULL;
    }
    Item *item = (Item *)malloc(sizeof(Item));
    if (item == NULL) {
        return NULL;
    }
    copy_field(item->id, ID_CAP, id);
    copy_field(item->kind, KIND_CAP, kind);
    item->risk = risk;
    item->obs = 0;
    copy_field(item->status, STATUS_CAP, "open");
    copy_field(item->name, NAME_CAP, name);
    store->items[store->count] = item;
    store->count += 1;
    return item;
}

bool store_erase(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i]->id, id) == 0) {
            free(store->items[i]);
            for (int j = i; j + 1 < store->count; j += 1) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return true;
        }
    }
    return false;
}

int store_count(Store *store) {
    return store->count;
}

int store_collect(Store *store, const char *status, Item **out, int cap) {
    int n = 0;
    for (int i = 0; i < store->count && n < cap; i += 1) {
        Item *item = store->items[i];
        if (strcmp(status, "ALL") == 0 || strcmp(item->status, status) == 0) {
            out[n] = item;
            n += 1;
        }
    }
    return n;
}

int store_active(Store *store, Item **out, int cap) {
    int n = 0;
    for (int i = 0; i < store->count && n < cap; i += 1) {
        Item *item = store->items[i];
        if (strcmp(item->status, "removed") != 0) {
            out[n] = item;
            n += 1;
        }
    }
    return n;
}

void store_counts(Store *store, Tally *tally) {
    tally->open_count = 0;
    tally->quarantined_count = 0;
    tally->removed_count = 0;
    for (int i = 0; i < store->count; i += 1) {
        const char *status = store->items[i]->status;
        if (strcmp(status, "open") == 0) {
            tally->open_count += 1;
        } else if (strcmp(status, "quarantined") == 0) {
            tally->quarantined_count += 1;
        } else if (strcmp(status, "removed") == 0) {
            tally->removed_count += 1;
        }
    }
}
