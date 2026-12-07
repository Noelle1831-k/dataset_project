#include "common.h"

bool dom_in_range(int64_t value, int64_t low, int64_t high) {
    return low <= value && value <= high;
}

bool dom_valid_filter(const char *name) {
    return strcmp(name, "NONE") == 0 || strcmp(name, "GRAY") == 0 ||
           strcmp(name, "SEPIA") == 0 || strcmp(name, "BLUR") == 0 ||
           strcmp(name, "SHARPEN") == 0;
}

bool dom_valid_shape(const char *kind) {
    return strcmp(kind, "RECT") == 0 || strcmp(kind, "CIRCLE") == 0 ||
           strcmp(kind, "TRIANGLE") == 0 || strcmp(kind, "LINE") == 0;
}

int64_t dom_filter_code(const char *name) {
    if (strcmp(name, "GRAY") == 0) return 1;
    if (strcmp(name, "SEPIA") == 0) return 2;
    if (strcmp(name, "BLUR") == 0) return 3;
    if (strcmp(name, "SHARPEN") == 0) return 4;
    return 0;
}

int64_t dom_edit_code(const char *operation) {
    if (strcmp(operation, "CROP") == 0) return 1;
    if (strcmp(operation, "RESIZE") == 0) return 2;
    if (strcmp(operation, "ROTATE") == 0) return 3;
    if (strcmp(operation, "BRIGHT") == 0) return 4;
    if (strcmp(operation, "CONTRAST") == 0) return 5;
    if (strcmp(operation, "FILTER") == 0) return 6;
    if (strcmp(operation, "TEXT") == 0) return 7;
    if (strcmp(operation, "SHAPE") == 0) return 8;
    return 0;
}

int64_t dom_checksum_seed(int64_t width, int64_t height, int64_t bg) {
    return (width * 100003LL + height * 100019LL + bg * 1009LL + 17LL) % HASH_MOD;
}

void dom_new_image(Image *image, const char *id, int64_t width, int64_t height,
                   int64_t bg) {
    memset(image, 0, sizeof(*image));
    snprintf(image->id, sizeof(image->id), "%s", id);
    image->width = width;
    image->height = height;
    image->bg = bg;
    snprintf(image->filter_name, sizeof(image->filter_name), "NONE");
    image->checksum = dom_checksum_seed(width, height, bg);
    image->active = true;
}

void dom_clone_image(Image *target, const Image *source) {
    memcpy(target, source, sizeof(*target));
}

int64_t dom_ink(const Image *image) {
    return image->textlen * 10LL + image->area;
}

void dom_stamp(Image *image, const char *operation, int64_t first, int64_t second) {
    image->revision += 1;
    int64_t mixed = image->checksum * 131LL + dom_edit_code(operation) * 1009LL;
    mixed += llabs(first) * 17LL + llabs(second) * 13LL;
    mixed += image->revision * 37LL;
    image->checksum = mixed % HASH_MOD;
}

const char *dom_state_name(const Image *image) {
    return image->active ? "active" : "removed";
}
