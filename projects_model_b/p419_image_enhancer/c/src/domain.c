#include "common.h"

int dom_clamp(int64_t value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return (int)value;
}

int64_t dom_trunc_div(int64_t a, int64_t b) {
    if (a >= 0) {
        return a / b;
    }
    return -((-a) / b);
}

Image dom_build_image(const char *id, int width, int height, int seed) {
    Image image;
    memset(&image, 0, sizeof(image));
    strncpy(image.id, id, MAX_ID);
    image.w = width;
    image.h = height;
    const size_t total = (size_t)width * (size_t)height;
    image.px = (uint8_t *)malloc(total * sizeof(uint8_t));
    if (image.px == NULL) {
        return image;
    }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int value = seed * 37 + y * 53 + x * 71 + x * y * 13;
            image.px[(size_t)y * (size_t)width + (size_t)x] = (uint8_t)(value & 255);
        }
    }
    return image;
}

Image dom_clone(const Image *source) {
    Image copy;
    memset(&copy, 0, sizeof(copy));
    copy.w = source->w;
    copy.h = source->h;
    strncpy(copy.id, source->id, MAX_ID);
    const size_t total = (size_t)source->w * (size_t)source->h;
    copy.px = (uint8_t *)malloc(total * sizeof(uint8_t));
    if (copy.px != NULL && source->px != NULL) {
        memcpy(copy.px, source->px, total * sizeof(uint8_t));
    }
    return copy;
}

void dom_free(Image *image) {
    free(image->px);
    image->px = NULL;
}

int64_t dom_checksum(const Image *image) {
    int64_t total = 0;
    const size_t count = (size_t)image->w * (size_t)image->h;
    for (size_t index = 0; index < count; index++) {
        total += (int64_t)image->px[index] * (int64_t)((index % 11) + 1);
    }
    return total;
}
