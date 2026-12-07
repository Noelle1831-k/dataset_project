#include "app.h"

void init_store(Store *store) {
    store->count = 0;
    for (int idx = 0; idx < MAX_IMAGES; idx += 1) {
        store->histories[idx].entries = NULL;
        store->histories[idx].length = 0;
        store->histories[idx].capacity = 0;
    }
}

int store_find(Store *store, const char *ident) {
    for (int idx = 0; idx < store->count; idx += 1) {
        if (strcmp(store->items[idx].ident, ident) == 0) {
            return idx;
        }
    }
    return -1;
}

bool store_add(Store *store, const char *ident, int width, int height, int seed) {
    if (store->count >= MAX_IMAGES || store_find(store, ident) >= 0) {
        return false;
    }
    Image *image = &store->items[store->count];
    strncpy(image->ident, ident, sizeof(image->ident) - 1);
    image->ident[sizeof(image->ident) - 1] = '\0';
    image->width = width;
    image->height = height;
    image->count = width * height;
    image->pixels = (int *)malloc(sizeof(int) * (size_t)(image->count * CHANNELS));
    if (image->pixels == NULL) {
        return false;
    }
    strcpy(image->last_filter, "-");
    image->applied = 0;
    for (int idx = 0; idx < image->count; idx += 1) {
        int red = (idx * 37 + seed * 11) % 256;
        int green = (idx * 53 + seed * 17 + 7) % 256;
        int blue = (idx * 97 + seed * 23 + 13) % 256;
        int base = idx * CHANNELS;
        image->pixels[base] = red;
        image->pixels[base + 1] = green;
        image->pixels[base + 2] = blue;
    }
    store->count += 1;
    return true;
}

int store_ids(Store *store, char ids[][MAX_TOKEN]) {
    int count = store->count;
    for (int idx = 0; idx < count; idx += 1) {
        strncpy(ids[idx], store->items[idx].ident, MAX_TOKEN - 1);
        ids[idx][MAX_TOKEN - 1] = '\0';
    }
    for (int left = 0; left < count; left += 1) {
        for (int right = left + 1; right < count; right += 1) {
            if (strcmp(ids[left], ids[right]) > 0) {
                char swap[MAX_TOKEN];
                strcpy(swap, ids[left]);
                strcpy(ids[left], ids[right]);
                strcpy(ids[right], swap);
            }
        }
    }
    return count;
}

History *store_stack(Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return NULL;
    }
    return &store->histories[index];
}

void store_free(Store *store) {
    for (int idx = 0; idx < store->count; idx += 1) {
        free(store->items[idx].pixels);
        store->items[idx].pixels = NULL;
        History *history = &store->histories[idx];
        for (int slot = 0; slot < history->length; slot += 1) {
            free(history->entries[slot].pixels);
        }
        free(history->entries);
        history->entries = NULL;
        history->length = 0;
        history->capacity = 0;
    }
    store->count = 0;
}
