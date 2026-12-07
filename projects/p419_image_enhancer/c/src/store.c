#include "app.h"

Image *image_new(const char *iid, int w, int h, int r, int g, int b) {
    Image *image = (Image *)malloc(sizeof(Image));
    if (image == NULL) {
        return NULL;
    }
    snprintf(image->iid, ID_SIZE, "%s", iid);
    image->w = w;
    image->h = h;
    image->pix = (int *)malloc((size_t)(w * h * 3) * sizeof(int));
    if (image->pix == NULL) {
        free(image);
        return NULL;
    }
    for (int pos = 0; pos < w * h * 3; pos += 3) {
        image->pix[pos] = r;
        image->pix[pos + 1] = g;
        image->pix[pos + 2] = b;
    }
    return image;
}

Image *image_clone(const Image *source) {
    Image *copy = (Image *)malloc(sizeof(Image));
    if (copy == NULL) {
        return NULL;
    }
    copy->iid[0] = '\0';
    snprintf(copy->iid, ID_SIZE, "%s", source->iid);
    copy->w = source->w;
    copy->h = source->h;
    size_t bytes = (size_t)(source->w * source->h * 3) * sizeof(int);
    copy->pix = (int *)malloc(bytes);
    if (copy->pix == NULL) {
        free(copy);
        return NULL;
    }
    memcpy(copy->pix, source->pix, bytes);
    return copy;
}

void image_free(Image *image) {
    if (image != NULL) {
        free(image->pix);
        free(image);
    }
}

int image_offset(const Image *image, int x, int y) {
    return (y * image->w + x) * 3;
}

void image_pixel(const Image *image, int x, int y, int *r, int *g, int *b) {
    int pos = image_offset(image, x, y);
    *r = image->pix[pos];
    *g = image->pix[pos + 1];
    *b = image->pix[pos + 2];
}

void image_put(Image *image, int x, int y, int r, int g, int b) {
    int pos = image_offset(image, x, y);
    image->pix[pos] = r;
    image->pix[pos + 1] = g;
    image->pix[pos + 2] = b;
}

static int store_index(const Store *store, const char *iid) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index]->iid, iid) == 0) {
            return index;
        }
    }
    return -1;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

bool store_has(const Store *store, const char *iid) {
    return store_index(store, iid) >= 0;
}

Image *store_get(const Store *store, const char *iid) {
    int index = store_index(store, iid);
    if (index < 0) {
        return NULL;
    }
    return store->items[index];
}

bool store_add(Store *store, Image *image) {
    if (store->count >= MAX_IMAGES || store_has(store, image->iid)) {
        return false;
    }
    store->items[store->count] = image;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *iid) {
    int index = store_index(store, iid);
    if (index < 0) {
        return false;
    }
    image_free(store->items[index]);
    for (int pos = index; pos + 1 < store->count; pos += 1) {
        store->items[pos] = store->items[pos + 1];
    }
    store->count -= 1;
    return true;
}

bool store_replace(Store *store, Image *image, Image *replacement) {
    int index = store_index(store, image->iid);
    if (index < 0) {
        return false;
    }
    image_free(store->items[index]);
    store->items[index] = replacement;
    return true;
}

void store_clear(Store *store) {
    for (int index = 0; index < store->count; index += 1) {
        image_free(store->items[index]);
    }
    store->count = 0;
}
