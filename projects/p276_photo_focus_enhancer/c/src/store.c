#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

Image *store_get(Store *store, const char *ident) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->images[i].ident, ident) == 0) {
            return &store->images[i];
        }
    }
    return NULL;
}

int pixel_index(const Image *image, int x, int y) {
    return y * image->w + x;
}

const char *store_create(Store *store, const char *ident, int w, int h, int seed) {
    if (store_get(store, ident) != NULL) {
        return "EXISTS";
    }
    if (store->count >= MAX_IMAGES) {
        return "CAPACITY";
    }
    Image *image = &store->images[store->count];
    snprintf(image->ident, sizeof(image->ident), "%s", ident);
    image->w = w;
    image->h = h;
    image->seed = seed;
    image->history = NULL;
    image->history_count = 0;
    image->history_capacity = 0;
    int size = w * h;
    image->pixels = (int *)malloc((size_t)size * sizeof(int));
    if (image->pixels == NULL) {
        return "MEMORY";
    }
    int base = (seed % 256) * 73 + 19;
    for (int y = 0; y < h; y += 1) {
        for (int x = 0; x < w; x += 1) {
            image->pixels[y * w + x] = (base + (y * w + x) * 37) % 256;
        }
    }
    store->count += 1;
    return NULL;
}
