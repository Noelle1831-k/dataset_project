#include "app.h"

long long id_seed(const char *lid) {
    long long seed = 7;
    size_t index = 0;
    while (lid[index] != '\0') {
        seed = (seed * 131 + (long long)lid[index]) % SEED_MOD;
        index += 1;
    }
    return seed;
}

void seed_pixels(const char *lid, int total, int base, int texture, int *pixels) {
    int amplitude = texture / 500;
    long long seed = id_seed(lid);
    int index = 0;
    for (index = 0; index < total; index += 1) {
        seed = (seed * SEED_MUL) % SEED_MOD;
        int wave = (int)(seed % 201) - 100;
        int delta = trunc_div(wave * amplitude, 100);
        pixels[index] = clamp_int(base + delta, 0, 255);
    }
}

void layer_init(Layer *layer, const char *lid, int w, int h, int base, int texture, int stroke) {
    strncpy(layer->lid, lid, MAX_ID_BUF - 1);
    layer->lid[MAX_ID_BUF - 1] = '\0';
    layer->w = w;
    layer->h = h;
    layer->base = base;
    layer->texture = texture;
    layer->stroke = stroke;
    layer->edits = 0;
    strcpy(layer->palette, "MONO");
    seed_pixels(layer->lid, w * h, base, texture, layer->pixels);
}

void layer_copy(Layer *dst, const Layer *src) {
    *dst = *src;
}

Layer *store_find(Store *store, const char *lid) {
    int index = 0;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->layers[index].lid, lid) == 0) {
            return &store->layers[index];
        }
    }
    return NULL;
}

void store_insert(Store *store, const Layer *layer) {
    if (store->count >= MAX_LAYERS) {
        return;
    }
    layer_copy(&store->layers[store->count], layer);
    store->count += 1;
}

int store_drop(Store *store, const char *lid) {
    int index = 0;
    int walker = 0;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(store->layers[index].lid, lid) == 0) {
            break;
        }
    }
    if (index >= store->count) {
        return 0;
    }
    for (walker = index; walker + 1 < store->count; walker += 1) {
        store->layers[walker] = store->layers[walker + 1];
    }
    store->count -= 1;
    return 1;
}

int store_size(const Store *store) {
    return store->count;
}

void store_record(Store *store, const char *kind, const char *lid, const Layer *layer) {
    Snapshot *slot = NULL;
    if (store->hist_count >= MAX_HISTORY) {
        int index = 0;
        for (index = 0; index + 1 < store->hist_count; index += 1) {
            store->history[index] = store->history[index + 1];
        }
        store->hist_count = MAX_HISTORY - 1;
    }
    slot = &store->history[store->hist_count];
    strncpy(slot->kind, kind, sizeof(slot->kind) - 1);
    slot->kind[sizeof(slot->kind) - 1] = '\0';
    strncpy(slot->lid, lid, MAX_ID_BUF - 1);
    slot->lid[MAX_ID_BUF - 1] = '\0';
    slot->present = layer != NULL ? 1 : 0;
    if (layer != NULL) {
        layer_copy(&slot->layer, layer);
    }
    store->hist_count += 1;
}

void store_restore(Store *store, const Snapshot *entry) {
    Layer *existing = NULL;
    if (!entry->present) {
        store_drop(store, entry->lid);
        return;
    }
    existing = store_find(store, entry->lid);
    if (existing != NULL) {
        layer_copy(existing, &entry->layer);
        return;
    }
    if (store->count < MAX_LAYERS) {
        layer_copy(&store->layers[store->count], &entry->layer);
        store->count += 1;
    }
}

int store_history_size(const Store *store) {
    return store->hist_count;
}
