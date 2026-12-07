#include "common.h"

int dom_valid_id(const char *value) {
    size_t length = value == NULL ? 0 : strlen(value);
    size_t index = 0;
    if (length == 0 || length > 12) return 0;
    for (index = 0; index < length; index += 1) {
        char ch = value[index];
        if (!isalnum((unsigned char)ch) && ch != '_') return 0;
    }
    return 1;
}

Layer dom_make_layer(const char *id, int64_t width, int64_t height, int64_t z) {
    Layer layer;
    memset(&layer, 0, sizeof(layer));
    snprintf(layer.id, sizeof(layer.id), "%s", id);
    layer.width = width;
    layer.height = height;
    layer.z = z;
    snprintf(layer.status, sizeof(layer.status), "%s", DOM_STATUS_ACTIVE);
    return layer;
}

Layer dom_clone_layer(const Layer *layer) {
    Layer copy = *layer;
    return copy;
}

int64_t dom_clip_area(int64_t x, int64_t y, int64_t width, int64_t height, int64_t size) {
    int64_t half = size / 2;
    int64_t left = x - half;
    int64_t top = y - half;
    int64_t right = left + size;
    int64_t bottom = top + size;
    int64_t x0 = left > 0 ? left : 0;
    int64_t x1 = right < width ? right : width;
    int64_t y0 = top > 0 ? top : 0;
    int64_t y1 = bottom < height ? bottom : height;
    if (x1 <= x0 || y1 <= y0) return 0;
    return (x1 - x0) * (y1 - y0);
}

int64_t dom_ink_from_area(int64_t area, int64_t opacity) {
    return (area * opacity) / 100;
}
