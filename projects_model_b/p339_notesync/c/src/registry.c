#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->items);
    memset(registry, 0, sizeof(*registry));
}

static size_t lower_bound(const Registry *registry, const char *id, bool *found) {
    size_t low = 0;
    size_t high = registry->count;
    *found = false;
    while (low < high) {
        size_t middle = low + (high - low) / 2;
        int order = strcmp(registry->items[middle].id, id);
        if (order < 0) {
            low = middle + 1;
        } else {
            high = middle;
            if (order == 0) {
                *found = true;
            }
        }
    }
    return low;
}

ErrorCode reg_add(Registry *registry, const Note *note) {
    bool found = false;
    size_t position;
    if (dom_assert(note) != ST_OK) {
        return ERR_STATE;
    }
    position = lower_bound(registry, note->id, &found);
    if (found) {
        return ERR_EXISTS;
    }
    if (registry->count == registry->capacity) {
        size_t capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Note *items = (Note *)realloc(registry->items, capacity * sizeof(Note));
        if (items == NULL) {
            return ERR_STATE;
        }
        registry->items = items;
        registry->capacity = capacity;
    }
    memmove(&registry->items[position + 1], &registry->items[position],
            (registry->count - position) * sizeof(Note));
    registry->items[position] = *note;
    registry->count += 1;
    registry->active += 1;
    registry->total_words += note->words;
    return ERR_NONE;
}

ErrorCode reg_lookup(Registry *registry, const char *id, bool include_deleted,
                     Note **out) {
    bool found = false;
    size_t position = lower_bound(registry, id, &found);
    if (!found || position >= registry->count ||
        strcmp(registry->items[position].id, id) != 0) {
        return ERR_NOT_FOUND;
    }
    if (!include_deleted && !dom_is_active(&registry->items[position])) {
        return ERR_NOT_FOUND;
    }
    *out = &registry->items[position];
    return ERR_NONE;
}

void reg_tombstone(Registry *registry, Note *note) {
    note->active = 0;
    registry->active -= 1;
    registry->deleted += 1;
    registry->total_words -= note->words;
}

void reg_revive(Registry *registry, Note *note) {
    note->active = 1;
    registry->active += 1;
    registry->deleted -= 1;
    registry->total_words += note->words;
}

void reg_set_content(Registry *registry, Note *note, int64_t words,
                     const char *tag, const char *owner) {
    registry->total_words += words - note->words;
    note->words = words;
    snprintf(note->tag, sizeof(note->tag), "%s", tag);
    snprintf(note->owner, sizeof(note->owner), "%s", owner);
}

Note *reg_active_copy(Registry *registry, size_t *count) {
    Note *copy = NULL;
    size_t used = 0;
    *count = 0;
    if (registry->active == 0) {
        return NULL;
    }
    copy = (Note *)malloc((size_t)registry->active * sizeof(Note));
    if (copy == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < registry->count; ++index) {
        if (dom_is_active(&registry->items[index])) {
            copy[used++] = registry->items[index];
        }
    }
    *count = used;
    return copy;
}

Counters reg_counters(const Registry *registry) {
    Counters result;
    result.active = registry->active;
    result.deleted = registry->deleted;
    result.owners = 0;
    result.words = registry->total_words;
    return result;
}
