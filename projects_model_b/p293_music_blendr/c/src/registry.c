#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->count = 0;
}

bool reg_contains(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return true;
    }
    return false;
}

Track *reg_find(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
    }
    return NULL;
}

bool reg_put(Registry *registry, const Track *track) {
    Track *existing = reg_find(registry, track->id);
    if (existing != NULL) {
        *existing = *track;
        return true;
    }
    if (registry->count >= MAX_TRACKS) return false;
    registry->items[registry->count] = *track;
    ++registry->count;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            int tail = registry->count - i - 1;
            if (tail > 0) {
                memmove(&registry->items[i], &registry->items[i + 1],
                        (size_t)tail * sizeof(Track));
            }
            --registry->count;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}
