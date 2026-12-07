#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->next_clip = 1;
}

int reg_find_asset(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->asset_count; i++) {
        if (strcmp(registry->assets[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int reg_find_clip(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->clip_count; i++) {
        if (strcmp(registry->clips[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Asset *reg_get_asset(Registry *registry, const char *id) {
    int index = reg_find_asset(registry, id);
    return index < 0 ? NULL : &registry->assets[index];
}

Clip *reg_get_clip(Registry *registry, const char *id) {
    int index = reg_find_clip(registry, id);
    return index < 0 ? NULL : &registry->clips[index];
}

StatusCode reg_add_asset(Registry *registry, const Asset *asset) {
    if (reg_find_asset(registry, asset->id) >= 0) {
        return ST_EXISTS;
    }
    if (registry->asset_count >= MAX_ASSETS) {
        return ST_FULL;
    }
    registry->assets[registry->asset_count] = *asset;
    registry->asset_count++;
    return ST_OK;
}

StatusCode reg_add_clip(Registry *registry, const Asset *asset,
                        const char *track, int64_t start, int64_t in_ms,
                        int64_t out_ms, const char *effect, int strength,
                        int64_t gain, Clip **out) {
    if (registry->clip_count >= MAX_CLIPS) {
        return ST_FULL;
    }
    char id[ID_MAX];
    snprintf(id, sizeof(id), "c%" PRId64, registry->next_clip);
    Clip *slot = &registry->clips[registry->clip_count];
    StatusCode status = dom_make_clip(slot, id, asset, track, start, in_ms,
                                      out_ms, effect, strength, gain);
    if (status != ST_OK) {
        return status;
    }
    registry->clip_count++;
    registry->next_clip++;
    if (out != NULL) {
        *out = slot;
    }
    return ST_OK;
}

StatusCode reg_remove_clip(Registry *registry, const char *id) {
    int index = reg_find_clip(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (index + 1 < registry->clip_count) {
        memmove(&registry->clips[index], &registry->clips[index + 1],
                (size_t)(registry->clip_count - index - 1) * sizeof(Clip));
    }
    registry->clip_count--;
    return ST_OK;
}
