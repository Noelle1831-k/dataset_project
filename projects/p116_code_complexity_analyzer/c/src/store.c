#include "app.h"

static const char *FIELD_NAMES[FIELD_COUNT] = {
    "loc", "branches", "loops", "depth", "dupes"
};

Item *item_new(const char *id, const char *name, int loc, int branches,
               int loops, int depth, int dupes) {
    Item *item = (Item *)malloc(sizeof(Item));
    if (item == NULL) {
        return NULL;
    }
    memset(item->id, 0, sizeof(item->id));
    memset(item->name, 0, sizeof(item->name));
    strncpy(item->id, id, ID_MAX);
    strncpy(item->name, name, NAME_MAX);
    item->loc = loc;
    item->branches = branches;
    item->loops = loops;
    item->depth = depth;
    item->dupes = dupes;
    return item;
}

Item *item_clone(const Item *src) {
    if (src == NULL) {
        return NULL;
    }
    return item_new(src->id, src->name, src->loc, src->branches,
                    src->loops, src->depth, src->dupes);
}

void item_free(Item *item) {
    free(item);
}

int field_index(const char *name) {
    int idx = 0;
    for (idx = 0; idx < FIELD_COUNT; idx += 1) {
        if (strcmp(name, FIELD_NAMES[idx]) == 0) {
            return idx;
        }
    }
    return -1;
}

int item_get_field(const Item *item, int field) {
    if (field == 0) {
        return item->loc;
    }
    if (field == 1) {
        return item->branches;
    }
    if (field == 2) {
        return item->loops;
    }
    if (field == 3) {
        return item->depth;
    }
    return item->dupes;
}

void item_set_field(Item *item, int field, int value) {
    if (field == 0) {
        item->loc = value;
    } else if (field == 1) {
        item->branches = value;
    } else if (field == 2) {
        item->loops = value;
    } else if (field == 3) {
        item->depth = value;
    } else if (field == 4) {
        item->dupes = value;
    }
}

Store *store_new(void) {
    Store *store = (Store *)calloc(1, sizeof(Store));
    if (store == NULL) {
        return NULL;
    }
    store->size = 0;
    return store;
}

void store_free(Store *store) {
    int idx = 0;
    if (store == NULL) {
        return;
    }
    for (idx = 0; idx < store->size; idx += 1) {
        item_free(store->slots[idx]);
    }
    free(store);
}

int store_find(Store *store, const char *id) {
    int idx = 0;
    for (idx = 0; idx < store->size; idx += 1) {
        if (strcmp(store->slots[idx]->id, id) == 0) {
            return idx;
        }
    }
    return -1;
}

bool store_has(Store *store, const char *id) {
    return store_find(store, id) >= 0;
}

Item *store_get(Store *store, const char *id) {
    int idx = store_find(store, id);
    if (idx < 0) {
        return NULL;
    }
    return store->slots[idx];
}

bool store_put(Store *store, Item *item) {
    int idx = store_find(store, item->id);
    if (idx >= 0) {
        item_free(store->slots[idx]);
        store->slots[idx] = item;
        return true;
    }
    if (store->size >= STORE_CAP) {
        return false;
    }
    store->slots[store->size] = item;
    store->size += 1;
    return true;
}

bool store_remove(Store *store, const char *id) {
    int idx = store_find(store, id);
    int pos = 0;
    if (idx < 0) {
        return false;
    }
    item_free(store->slots[idx]);
    pos = idx;
    while (pos + 1 < store->size) {
        store->slots[pos] = store->slots[pos + 1];
        pos += 1;
    }
    store->size -= 1;
    store->slots[store->size] = NULL;
    return true;
}

int store_size(Store *store) {
    return store->size;
}

static int cmp_item_id(const void *left, const void *right) {
    const Item *a = *(const Item *const *)left;
    const Item *b = *(const Item *const *)right;
    return strcmp(a->id, b->id);
}

int store_sorted(Store *store, Item **out) {
    int idx = 0;
    for (idx = 0; idx < store->size; idx += 1) {
        out[idx] = store->slots[idx];
    }
    if (store->size > 1) {
        qsort(out, (size_t)store->size, sizeof(Item *), cmp_item_id);
    }
    return store->size;
}
