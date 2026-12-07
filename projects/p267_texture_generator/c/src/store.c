#include "app.h"

void layer_new(Layer *layer, const char *id, int w, int h, int seed) {
    strncpy(layer->id, id, ID_MAX);
    layer->id[ID_MAX] = '\0';
    layer->w = w;
    layer->h = h;
    layer->seed = seed;
    size_t count = (size_t)w * (size_t)h;
    layer->pixels = (int *)calloc(count, sizeof(int));
}

void layer_clone(Layer *dst, const Layer *src) {
    memcpy(dst->id, src->id, sizeof(dst->id));
    dst->w = src->w;
    dst->h = src->h;
    dst->seed = src->seed;
    size_t count = (size_t)src->w * (size_t)src->h;
    dst->pixels = (int *)malloc(count * sizeof(int));
    if (dst->pixels != NULL) {
        memcpy(dst->pixels, src->pixels, count * sizeof(int));
    }
}

void layer_free(Layer *layer) {
    free(layer->pixels);
    layer->pixels = NULL;
    layer->w = 0;
    layer->h = 0;
}

int layer_get(const Layer *layer, int x, int y) {
    return layer->pixels[(size_t)y * (size_t)layer->w + (size_t)x];
}

void layer_put(Layer *layer, int x, int y, int value) {
    layer->pixels[(size_t)y * (size_t)layer->w + (size_t)x] = value;
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    for (int i = 0; i < store->count; ++i) {
        layer_free(&store->items[i]);
    }
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

Layer *store_find(Store *store, const char *id) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Layer *layer) {
    if (store->count == store->capacity) {
        int fresh = store->capacity == 0 ? 8 : store->capacity * 2;
        Layer *grown = (Layer *)realloc(store->items, (size_t)fresh * sizeof(Layer));
        if (grown == NULL) {
            return false;
        }
        store->items = grown;
        store->capacity = fresh;
    }
    layer_clone(&store->items[store->count], layer);
    store->count += 1;
    return true;
}

bool store_replace(Store *store, const char *id, const Layer *layer) {
    Layer *slot = store_find(store, id);
    if (slot == NULL) {
        return store_add(store, layer);
    }
    layer_free(slot);
    layer_clone(slot, layer);
    return true;
}

void store_remove(Store *store, const char *id) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].id, id) == 0) {
            layer_free(&store->items[i]);
            for (int j = i + 1; j < store->count; ++j) {
                store->items[j - 1] = store->items[j];
            }
            store->count -= 1;
            return;
        }
    }
}

int checksum(const Layer *layer) {
    int acc = 0;
    size_t count = (size_t)layer->w * (size_t)layer->h;
    for (size_t i = 0; i < count; ++i) {
        acc = (int)(((long long)acc * 131 + layer->pixels[i] + (long long)i) % MODULUS);
    }
    return acc;
}

Totals totals(const Layer *layer) {
    Totals result;
    result.low = 255;
    result.high = 0;
    result.total = 0;
    size_t count = (size_t)layer->w * (size_t)layer->h;
    for (size_t i = 0; i < count; ++i) {
        int value = layer->pixels[i];
        if (value < result.low) {
            result.low = value;
        }
        if (value > result.high) {
            result.high = value;
        }
        result.total += value;
    }
    return result;
}

int distinct_count(const Layer *layer) {
    bool seen[256];
    memset(seen, 0, sizeof(seen));
    size_t count = (size_t)layer->w * (size_t)layer->h;
    for (size_t i = 0; i < count; ++i) {
        seen[layer->pixels[i]] = true;
    }
    int found = 0;
    for (int value = 0; value < 256; ++value) {
        if (seen[value]) {
            found += 1;
        }
    }
    return found;
}
