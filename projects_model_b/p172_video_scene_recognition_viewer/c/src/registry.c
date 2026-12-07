#include "common.h"

static bool reg_reserve(Registry *registry, size_t needed) {
    if (registry->capacity >= needed) {
        return true;
    }
    size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
    while (next < needed) {
        next *= 2;
    }
    Scene *grown = (Scene *)realloc(registry->items, next * sizeof(Scene));
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->capacity = next;
    return true;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

Scene *reg_find(Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Scene *scene) {
    if (reg_find(registry, scene->ident) != NULL) {
        return false;
    }
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    registry->items[registry->count] = *scene;
    registry->count++;
    return true;
}

bool reg_replace(Registry *registry, const Scene *scene) {
    Scene *found = reg_find(registry, scene->ident);
    if (found == NULL) {
        return false;
    }
    *found = *scene;
    return true;
}

bool reg_remove(Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].ident, ident) != 0) {
            continue;
        }
        if (index + 1 < registry->count) {
            memmove(&registry->items[index], &registry->items[index + 1],
                    (registry->count - index - 1) * sizeof(Scene));
        }
        registry->count--;
        return true;
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_duration(const Registry *registry) {
    int64_t total = 0;
    for (size_t index = 0; index < registry->count; index++) {
        total += registry->items[index].end - registry->items[index].start;
    }
    return total;
}

bool reg_snapshot(const Registry *registry, RegistryState *state) {
    state->items = NULL;
    state->count = registry->count;
    if (registry->count == 0) {
        return true;
    }
    state->items = (SceneRecord *)malloc(registry->count * sizeof(SceneRecord));
    if (state->items == NULL) {
        state->count = 0;
        return false;
    }
    for (size_t index = 0; index < registry->count; index++) {
        state->items[index] = dom_scene_record(&registry->items[index]);
    }
    return true;
}

void reg_restore(Registry *registry, const RegistryState *state) {
    registry->count = 0;
    if (!reg_reserve(registry, state->count)) {
        return;
    }
    for (size_t index = 0; index < state->count; index++) {
        registry->items[index] = dom_scene_from_record(state->items[index].ident,
                                                       &state->items[index]);
    }
    registry->count = state->count;
}

void reg_state_free(RegistryState *state) {
    free(state->items);
    state->items = NULL;
    state->count = 0;
}
