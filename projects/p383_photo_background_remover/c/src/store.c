#include "app.h"

int store_find(const Store *store, const char *image_id) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->images[i].image_id, image_id) == 0) {
            return i;
        }
    }
    return -1;
}

Image *store_lookup(Store *store, const char *image_id) {
    if (!need_id(image_id)) {
        return NULL;
    }
    int pos = store_find(store, image_id);
    if (pos < 0) {
        fail("NOTFOUND", image_id);
        return NULL;
    }
    return &store->images[pos];
}

Image *store_create(Store *store, const char *image_id, int width, int height, int seed) {
    if (!need_id(image_id)) {
        return NULL;
    }
    if (store_find(store, image_id) >= 0) {
        fail("EXISTS", image_id);
        return NULL;
    }
    if (store->count >= MAX_IMAGES) {
        fail("RANGE", "");
        return NULL;
    }
    if (!in_range(width, 1, MAX_DIM) || !in_range(height, 1, MAX_DIM)) {
        return NULL;
    }
    if (!in_range(seed, 0, 1000)) {
        return NULL;
    }
    Image *image = &store->images[store->count];
    snprintf(image->image_id, sizeof(image->image_id), "%s", image_id);
    image->width = width;
    image->height = height;
    image->replace_color = 255;
    image->bg_tone = 0;
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            int tone = (row * 61 + col * 37 + seed * 13) % 256;
            int at = row * width + col;
            image->pixels[at] = tone;
            image->mask[at] = 0;
        }
    }
    store->count += 1;
    return image;
}

void store_restore(Store *store, const Image *image) {
    int pos = store_find(store, image->image_id);
    if (pos < 0) {
        if (store->count < MAX_IMAGES) {
            store->images[store->count] = *image;
            store->count += 1;
        }
        return;
    }
    store->images[pos] = *image;
}

void store_discard(Store *store, const char *image_id) {
    int pos = store_find(store, image_id);
    if (pos < 0) {
        return;
    }
    for (int i = pos; i + 1 < store->count; ++i) {
        store->images[i] = store->images[i + 1];
    }
    store->count -= 1;
}

int store_count(const Store *store) {
    return store->count;
}

int corners_tone(const Image *image) {
    int w = image->width;
    int h = image->height;
    int a = image->pixels[0];
    int b = image->pixels[w - 1];
    int c = image->pixels[(h - 1) * w];
    int d = image->pixels[(h - 1) * w + (w - 1)];
    return (a + b + c + d) / 4;
}

Box bbox_of(const Image *image) {
    Box box;
    box.found = 0;
    box.x1 = image->width;
    box.y1 = image->height;
    box.x2 = -1;
    box.y2 = -1;
    for (int y = 0; y < image->height; ++y) {
        for (int x = 0; x < image->width; ++x) {
            if (image->mask[y * image->width + x] != 0) {
                continue;
            }
            if (x < box.x1) {
                box.x1 = x;
            }
            if (y < box.y1) {
                box.y1 = y;
            }
            if (x > box.x2) {
                box.x2 = x;
            }
            if (y > box.y2) {
                box.y2 = y;
            }
        }
    }
    if (box.x2 >= 0) {
        box.found = 1;
    }
    return box;
}
