#include "common.h"

static bool ensure_note_capacity(Registry *registry)
{
    if (registry->count < registry->cap) {
        return true;
    }
    size_t next = registry->cap == 0 ? 16 : registry->cap * 2;
    Note *grown = realloc(registry->notes, next * sizeof(Note));
    if (grown == NULL) {
        return false;
    }
    registry->notes = grown;
    registry->cap = next;
    return true;
}

static bool ensure_used_capacity(Registry *registry)
{
    if (registry->used_count < registry->used_cap) {
        return true;
    }
    size_t next = registry->used_cap == 0 ? 16 : registry->used_cap * 2;
    int64_t *grown = realloc(registry->used_ids, next * sizeof(int64_t));
    if (grown == NULL) {
        return false;
    }
    registry->used_ids = grown;
    registry->used_cap = next;
    return true;
}

void reg_init(Registry *registry)
{
    registry->notes = NULL;
    registry->count = 0;
    registry->cap = 0;
    registry->used_ids = NULL;
    registry->used_count = 0;
    registry->used_cap = 0;
}

void reg_destroy(Registry *registry)
{
    free(registry->notes);
    free(registry->used_ids);
    registry->notes = NULL;
    registry->used_ids = NULL;
    registry->count = 0;
    registry->used_count = 0;
}

bool reg_was_used(const Registry *registry, int64_t id)
{
    for (size_t i = 0; i < registry->used_count; ++i) {
        if (registry->used_ids[i] == id) {
            return true;
        }
    }
    return false;
}

bool reg_add(Registry *registry, const Note *note)
{
    if (reg_was_used(registry, note->id) || !ensure_note_capacity(registry) ||
        !ensure_used_capacity(registry)) {
        return false;
    }
    registry->notes[registry->count] = *note;
    ++registry->count;
    registry->used_ids[registry->used_count] = note->id;
    ++registry->used_count;
    return true;
}

bool reg_restore(Registry *registry, const Note *note)
{
    if (reg_get(registry, note->id) != NULL || !ensure_note_capacity(registry)) {
        return false;
    }
    registry->notes[registry->count] = *note;
    ++registry->count;
    if (!reg_was_used(registry, note->id)) {
        if (!ensure_used_capacity(registry)) {
            return false;
        }
        registry->used_ids[registry->used_count] = note->id;
        ++registry->used_count;
    }
    return true;
}

const Note *reg_get(const Registry *registry, int64_t id)
{
    for (size_t i = 0; i < registry->count; ++i) {
        if (registry->notes[i].id == id) {
            return &registry->notes[i];
        }
    }
    return NULL;
}

bool reg_replace(Registry *registry, const Note *note)
{
    for (size_t i = 0; i < registry->count; ++i) {
        if (registry->notes[i].id == note->id) {
            registry->notes[i] = *note;
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, int64_t id, Note *removed)
{
    for (size_t i = 0; i < registry->count; ++i) {
        if (registry->notes[i].id == id) {
            *removed = registry->notes[i];
            for (size_t j = i + 1; j < registry->count; ++j) {
                registry->notes[j - 1] = registry->notes[j];
            }
            --registry->count;
            return true;
        }
    }
    return false;
}

size_t reg_size(const Registry *registry)
{
    return registry->count;
}
