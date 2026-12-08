#include "common.h"

static Image ops_empty(const Image *source, int width, int height) {
    Image result;
    memset(&result, 0, sizeof(result));
    result.w = width;
    result.h = height;
    strncpy(result.id, source->id, MAX_ID);
    const size_t total = (size_t)width * (size_t)height;
    result.px = (uint8_t *)malloc(total * sizeof(uint8_t));
    return result;
}

Image ops_adjust(const Image *image, int brightness, int contrast) {
    Image result = ops_empty(image, image->w, image->h);
    if (result.px == NULL) {
        return result;
    }
    const size_t total = (size_t)image->w * (size_t)image->h;
    for (size_t index = 0; index < total; index++) {
        int value = (int)image->px[index];
        int64_t shifted = (int64_t)value + brightness + dom_trunc_div((int64_t)(value - 128) * contrast, 100);
        result.px[index] = (uint8_t)dom_clamp(shifted);
    }
    return result;
}

Image ops_filter(const Image *image, const char *name) {
    Image result = ops_empty(image, image->w, image->h);
    if (result.px == NULL) {
        return result;
    }
    const size_t total = (size_t)image->w * (size_t)image->h;
    for (size_t index = 0; index < total; index++) {
        int value = (int)image->px[index];
        int output;
        if (strcmp(name, "invert") == 0) {
            output = 255 - value;
        } else if (strcmp(name, "solarize") == 0) {
            output = value >= 128 ? 255 - value : value;
        } else if (strcmp(name, "posterize") == 0) {
            output = (value / 32) * 32;
        } else {
            output = value >= 128 ? 255 : 0;
        }
        result.px[index] = (uint8_t)dom_clamp(output);
    }
    return result;
}

Image ops_crop(const Image *image, int x, int y, int width, int height) {
    Image result = ops_empty(image, width, height);
    if (result.px == NULL) {
        return result;
    }
    for (int row = 0; row < height; row++) {
        const size_t source = (size_t)(y + row) * (size_t)image->w + (size_t)x;
        const size_t target = (size_t)row * (size_t)width;
        memcpy(result.px + target, image->px + source, (size_t)width);
    }
    return result;
}

Image ops_resize(const Image *image, int width, int height) {
    Image result = ops_empty(image, width, height);
    if (result.px == NULL) {
        return result;
    }
    for (int y = 0; y < height; y++) {
        const int source_y = (y * image->h) / height;
        for (int x = 0; x < width; x++) {
            const int source_x = (x * image->w) / width;
            result.px[(size_t)y * (size_t)width + (size_t)x] =
                image->px[(size_t)source_y * (size_t)image->w + (size_t)source_x];
        }
    }
    return result;
}
