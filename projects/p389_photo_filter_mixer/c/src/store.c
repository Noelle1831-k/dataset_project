#include "app.h"

unsigned char *make_pixels(int n, int seed) {
    int total = n * 3;
    unsigned char *buf = (unsigned char *)malloc((size_t)total);
    if (buf == NULL) {
        return NULL;
    }
    uint32_t state = (uint32_t)seed & 0x7FFFFFFFu;
    for (int i = 0; i < total; i += 1) {
        state = (state * 1103515245u + 12345u) & 0x7FFFFFFFu;
        buf[i] = (unsigned char)((state >> 16) & 0xFFu);
    }
    return buf;
}

Image *store_find_image(Store *st, const char *id) {
    for (int i = 0; i < st->ni; i += 1) {
        if (strcmp(st->images[i].id, id) == 0) {
            return &st->images[i];
        }
    }
    return NULL;
}

Filter *store_find_filter(Store *st, const char *id) {
    for (int i = 0; i < st->nf; i += 1) {
        if (strcmp(st->filters[i].id, id) == 0) {
            return &st->filters[i];
        }
    }
    return NULL;
}

Image *store_add_image(Store *st, const char *id, int w, int h, int seed) {
    if (st->ni >= MAX_IMAGES) {
        return NULL;
    }
    Image *img = &st->images[st->ni];
    memset(img, 0, sizeof(Image));
    strcpy(img->id, id);
    img->w = w;
    img->h = h;
    img->n = w * h;
    img->rev = 0;
    img->hist_len = 0;
    img->px = make_pixels(img->n, seed);
    if (img->px == NULL) {
        return NULL;
    }
    st->ni += 1;
    return img;
}

Filter *store_add_filter(Store *st, const char *id, const char *op) {
    if (st->nf >= MAX_FILTERS) {
        return NULL;
    }
    Filter *filt = &st->filters[st->nf];
    memset(filt, 0, sizeof(Filter));
    strcpy(filt->id, id);
    strncpy(filt->op, op, sizeof(filt->op) - 1);
    st->nf += 1;
    return filt;
}

void store_free(Store *st) {
    for (int i = 0; i < st->ni; i += 1) {
        Image *img = &st->images[i];
        free(img->px);
        for (int j = 0; j < img->hist_len; j += 1) {
            free(img->snaps[j]);
        }
    }
    st->ni = 0;
    st->nf = 0;
}
