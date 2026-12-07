#include "common.h"

static bool reg_reserve(Registry *registry, int needed) {
    int capacity;
    Note *grown;
    if (needed <= registry->capacity) {
        return true;
    }
    capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Note *)realloc(registry->notes, (size_t)capacity * sizeof(Note));
    if (grown == NULL) {
        return false;
    }
    registry->notes = grown;
    registry->capacity = capacity;
    return true;
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->next_id = 1;
}

void reg_free(Registry *registry) {
    free(registry->notes);
    memset(registry, 0, sizeof(*registry));
}

int64_t reg_allocate_id(Registry *registry) {
    int64_t reserved = registry->next_id;
    registry->next_id += 1;
    return reserved;
}

bool reg_add(Registry *registry, const Note *note) {
    if (registry->count >= NOTE_CAPACITY) {
        return false;
    }
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    registry->notes[registry->count] = *note;
    registry->count++;
    registry->created++;
    return true;
}

const Note *reg_get(const Registry *registry, int64_t id) {
    int index;
    for (index = 0; index < registry->count; index++) {
        if (registry->notes[index].id == id) {
            return &registry->notes[index];
        }
    }
    return NULL;
}

const Note *reg_at(const Registry *registry, int index) {
    if (index < 0 || index >= registry->count) {
        return NULL;
    }
    return &registry->notes[index];
}

bool reg_replace(Registry *registry, const Note *note) {
    int index;
    for (index = 0; index < registry->count; index++) {
        if (registry->notes[index].id == note->id) {
            registry->notes[index] = *note;
            registry->updated++;
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, int64_t id) {
    int index;
    for (index = 0; index < registry->count; index++) {
        if (registry->notes[index].id == id) {
            if (index + 1 < registry->count) {
                memmove(&registry->notes[index], &registry->notes[index + 1],
                        (size_t)(registry->count - index - 1) * sizeof(Note));
            }
            registry->count--;
            registry->removed++;
            return true;
        }
    }
    return false;
}

bool reg_snapshot(const Registry *registry, RegistrySnapshot *snapshot) {
    memset(snapshot, 0, sizeof(*snapshot));
    snapshot->count = registry->count;
    snapshot->next_id = registry->next_id;
    snapshot->created = registry->created;
    snapshot->updated = registry->updated;
    snapshot->removed = registry->removed;
    if (registry->count == 0) {
        return true;
    }
    snapshot->notes = (Note *)malloc((size_t)registry->count * sizeof(Note));
    if (snapshot->notes == NULL) {
        snapshot->count = 0;
        return false;
    }
    memcpy(snapshot->notes, registry->notes,
           (size_t)registry->count * sizeof(Note));
    return true;
}

bool reg_restore(Registry *registry, RegistrySnapshot *snapshot) {
    free(registry->notes);
    registry->notes = snapshot->notes;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    registry->next_id = snapshot->next_id;
    registry->created = snapshot->created;
    registry->updated = snapshot->updated;
    registry->removed = snapshot->removed;
    snapshot->notes = NULL;
    snapshot->count = 0;
    return true;
}

void reg_snapshot_free(RegistrySnapshot *snapshot) {
    free(snapshot->notes);
    memset(snapshot, 0, sizeof(*snapshot));
}
