#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->operations = 0;
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->tracks[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

bool reg_add(Registry *registry, const Track *track) {
    if (reg_find(registry, track->id) >= 0 || registry->count >= MAX_TRACKS) {
        return false;
    }
    registry->tracks[registry->count++] = *track;
    registry->operations++;
    return true;
}

bool reg_get(const Registry *registry, const char *id, Track *out) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return false;
    }
    *out = registry->tracks[index];
    return true;
}

bool reg_remove(Registry *registry, const char *id, Track *out) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return false;
    }
    *out = registry->tracks[index];
    for (int cursor = index; cursor + 1 < registry->count; cursor++) {
        registry->tracks[cursor] = registry->tracks[cursor + 1];
    }
    registry->count--;
    registry->operations++;
    return true;
}

bool reg_replace(Registry *registry, const Track *track) {
    int index = reg_find(registry, track->id);
    if (index < 0) {
        return false;
    }
    registry->tracks[index] = *track;
    registry->operations++;
    return true;
}

void reg_put_back(Registry *registry, const Track *track) {
    int index = reg_find(registry, track->id);
    if (index >= 0) {
        registry->tracks[index] = *track;
    } else if (registry->count < MAX_TRACKS) {
        registry->tracks[registry->count++] = *track;
    }
}

const Track *reg_at(const Registry *registry, int index) {
    if (index < 0 || index >= registry->count) {
        return NULL;
    }
    return &registry->tracks[index];
}

int reg_count(const Registry *registry) {
    return registry->count;
}
