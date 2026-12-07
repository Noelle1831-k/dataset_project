#include "common.h"

Asset *reg_find(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

Asset *reg_create(Registry *reg, const char *id, int64_t width, int64_t height,
                  int64_t base, int64_t intensity) {
    if (reg->count >= MAX_ASSETS || reg_find(reg, id) != NULL) {
        return NULL;
    }
    Asset *asset = &reg->items[reg->count];
    memset(asset, 0, sizeof(*asset));
    strcpy(asset->id, id);
    asset->width = width;
    asset->height = height;
    asset->base = base;
    asset->intensity = intensity;
    reg->count++;
    return asset;
}

int reg_count(const Registry *reg) {
    return reg->count;
}
