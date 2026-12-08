#include "common.h"

static bool reg_reserve(Registry *registry, int64_t needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    int64_t capacity = registry->capacity == 0 ? 8 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    FileRecord *items = realloc(registry->items, (size_t)capacity * sizeof(FileRecord));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = capacity;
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

bool reg_add(Registry *registry, const FileRecord *record) {
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    registry->items[registry->count] = dom_clone(record);
    registry->count++;
    return true;
}

int64_t reg_find(const Registry *registry, const char *file_id) {
    for (int64_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].file_id, file_id) == 0) {
            return index;
        }
    }
    return -1;
}

FileRecord *reg_get(Registry *registry, const char *file_id) {
    int64_t index = reg_find(registry, file_id);
    return index < 0 ? NULL : &registry->items[index];
}

bool reg_remove(Registry *registry, const char *file_id) {
    int64_t index = reg_find(registry, file_id);
    if (index < 0) {
        return false;
    }
    for (int64_t cursor = index + 1; cursor < registry->count; cursor++) {
        registry->items[cursor - 1] = registry->items[cursor];
    }
    registry->count--;
    return true;
}

int64_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_audited_count(const Registry *registry) {
    int64_t total = 0;
    for (int64_t index = 0; index < registry->count; index++) {
        if (registry->items[index].audits > 0) {
            total++;
        }
    }
    return total;
}

bool reg_capture(const Registry *registry, RegistryState *state) {
    state->count = registry->count;
    state->items = NULL;
    if (registry->count == 0) {
        return true;
    }
    state->items = malloc((size_t)registry->count * sizeof(FileRecord));
    if (state->items == NULL) {
        state->count = 0;
        return false;
    }
    for (int64_t index = 0; index < registry->count; index++) {
        state->items[index] = dom_clone(&registry->items[index]);
    }
    return true;
}

bool reg_restore(Registry *registry, const RegistryState *state) {
    if (!reg_reserve(registry, state->count)) {
        return false;
    }
    for (int64_t index = 0; index < state->count; index++) {
        registry->items[index] = state->items[index];
    }
    registry->count = state->count;
    return true;
}

void reg_state_free(RegistryState *state) {
    free(state->items);
    state->items = NULL;
    state->count = 0;
}
