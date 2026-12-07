#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

Track *reg_find(Registry *registry, const char *name)
{
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->tracks[i].name, name) == 0) {
            return &registry->tracks[i];
        }
    }
    return NULL;
}

const Track *reg_find_const(const Registry *registry, const char *name)
{
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->tracks[i].name, name) == 0) {
            return &registry->tracks[i];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Track *track)
{
    if (reg_find(registry, track->name) != NULL) {
        return ST_DUPLICATE;
    }
    if (registry->count >= MAX_TRACKS) {
        return ST_LIMIT;
    }
    int at = 0;
    while (at < registry->count &&
           strcmp(registry->tracks[at].name, track->name) < 0) {
        ++at;
    }
    for (int i = registry->count; i > at; --i) {
        registry->tracks[i] = registry->tracks[i - 1];
    }
    registry->tracks[at] = *track;
    ++registry->count;
    return ST_OK;
}

StatusCode reg_add_key(Registry *registry, Track *track, const Keyframe *key)
{
    (void)registry;
    if (track == NULL || track->key_count >= MAX_KEYS) {
        return ST_LIMIT;
    }
    if (dom_find_key(track, key->frame) != NULL) {
        return ST_DUPLICATE;
    }
    track->keys[track->key_count] = *key;
    ++track->key_count;
    dom_sort_keys(track);
    return ST_OK;
}

bool reg_remove_key(Registry *registry, Track *track, int64_t frame)
{
    (void)registry;
    if (track == NULL) {
        return false;
    }
    for (int i = 0; i < track->key_count; ++i) {
        if (track->keys[i].frame == frame) {
            for (int j = i; j + 1 < track->key_count; ++j) {
                track->keys[j] = track->keys[j + 1];
            }
            --track->key_count;
            return true;
        }
    }
    return false;
}
