#include "app.h"

static bool store_reserve(Store *store, int need) {
    if (need <= store->cap) {
        return true;
    }
    int next = store->cap == 0 ? 8 : store->cap;
    while (next < need) {
        next = next * 2;
    }
    Layer *items = (Layer *)realloc(store->items, (size_t)next * sizeof(Layer));
    if (items == NULL) {
        return false;
    }
    store->items = items;
    store->cap = next;
    return true;
}

Layer build_layer(const char *ident, long long w, long long h) {
    Layer layer;
    memset(&layer, 0, sizeof(Layer));
    strncpy(layer.id, ident, GFX_MAX_ID);
    layer.id[GFX_MAX_ID] = '\0';
    strcpy(layer.parent, "-");
    strcpy(layer.tag, "-");
    strcpy(layer.shape, "-");
    layer.w = w;
    layer.h = h;
    layer.bright = 0;
    layer.contrast = 0;
    layer.pixels = w * h;
    layer.rev = 1;
    layer.font = 12;
    layer.angle = 0;
    return layer;
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

void store_reset(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

int store_count(const Store *store) {
    return store->count;
}

Layer *store_find(Store *store, const char *ident) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].id, ident) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Layer *layer) {
    if (store_find(store, layer->id) != NULL) {
        return false;
    }
    if (!store_reserve(store, store->count + 1)) {
        return false;
    }
    store->items[store->count] = *layer;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *ident) {
    int at = -1;
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].id, ident) == 0) {
            at = i;
            break;
        }
    }
    if (at < 0) {
        return false;
    }
    for (int i = at; i + 1 < store->count; ++i) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    return true;
}

int store_collect(const Store *store, Layer *out, int max) {
    int n = store->count < max ? store->count : max;
    for (int i = 0; i < n; ++i) {
        out[i] = store->items[i];
    }
    return n;
}

static int layer_id_compare(const void *a, const void *b) {
    const Layer *left = (const Layer *)a;
    const Layer *right = (const Layer *)b;
    return strcmp(left->id, right->id);
}

Layer *store_sorted(const Store *store, int *out_count) {
    *out_count = store->count;
    if (store->count == 0) {
        return NULL;
    }
    Layer *copy = (Layer *)malloc((size_t)store->count * sizeof(Layer));
    if (copy == NULL) {
        *out_count = 0;
        return NULL;
    }
    for (int i = 0; i < store->count; ++i) {
        copy[i] = store->items[i];
    }
    qsort(copy, (size_t)store->count, sizeof(Layer), layer_id_compare);
    return copy;
}

Snapshot store_capture(const Store *store) {
    Snapshot snap;
    snap.count = store->count;
    snap.items = NULL;
    if (store->count > 0) {
        snap.items = (Layer *)malloc((size_t)store->count * sizeof(Layer));
        if (snap.items != NULL) {
            for (int i = 0; i < store->count; ++i) {
                snap.items[i] = store->items[i];
            }
        } else {
            snap.count = 0;
        }
    }
    return snap;
}

void store_restore(Store *store, const Snapshot *snap) {
    store_reset(store);
    for (int i = 0; i < snap->count; ++i) {
        store_add(store, &snap->items[i]);
    }
}

void snapshot_free(Snapshot *snap) {
    free(snap->items);
    snap->items = NULL;
    snap->count = 0;
}

bool prefix_match(const char *value, const char *prefix) {
    if (strcmp(prefix, "-") == 0) {
        return true;
    }
    size_t plen = strlen(prefix);
    size_t vlen = strlen(value);
    if (plen > vlen) {
        return false;
    }
    return strncmp(value, prefix, plen) == 0;
}
