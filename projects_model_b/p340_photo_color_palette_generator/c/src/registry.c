#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Photo *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->used; ++i) {
        if (reg->photos[i].active && strcmp(reg->photos[i].id, id) == 0) {
            return &reg->photos[i];
        }
    }
    return NULL;
}

StatusCode reg_require(Registry *reg, const char *id, Photo **out) {
    Photo *photo = reg_find(reg, id);
    if (photo == NULL) return ST_NOT_FOUND;
    *out = photo;
    return ST_OK;
}

StatusCode reg_put(Registry *reg, const Photo *photo) {
    Photo *existing = reg_find(reg, photo->id);
    if (existing != NULL) {
        dom_clone(existing, photo);
        existing->active = true;
        return ST_OK;
    }
    for (int i = 0; i < reg->used; ++i) {
        if (!reg->photos[i].active) {
            dom_clone(&reg->photos[i], photo);
            reg->photos[i].active = true;
            return ST_OK;
        }
    }
    if (reg->used >= MAX_PHOTOS) return ST_LIMIT;
    dom_clone(&reg->photos[reg->used], photo);
    reg->photos[reg->used].active = true;
    reg->used += 1;
    return ST_OK;
}

void reg_remove(Registry *reg, const char *id) {
    Photo *photo = reg_find(reg, id);
    if (photo != NULL) photo->active = false;
}

int reg_size(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->used; ++i) {
        if (reg->photos[i].active) total += 1;
    }
    return total;
}
