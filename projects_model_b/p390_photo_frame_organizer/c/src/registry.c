#include "common.h"

static int reg_compare(const void *left, const void *right) {
    const Frame *a = (const Frame *)left;
    const Frame *b = (const Frame *)right;
    return strcmp(a->id, b->id);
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

Frame *reg_find(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) return true;
    }
    return false;
}

bool reg_put(Registry *registry, const Frame *frame) {
    Frame *existing = reg_find(registry, frame->id);
    if (existing != NULL) {
        *existing = *frame;
        return true;
    }
    if (registry->count == registry->capacity) {
        size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Frame *items = (Frame *)realloc(registry->items, next * sizeof(Frame));
        if (items == NULL) return false;
        registry->items = items;
        registry->capacity = next;
    }
    registry->items[registry->count++] = *frame;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            size_t remaining = registry->count - index - 1;
            if (remaining > 0) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        remaining * sizeof(Frame));
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

Frame *reg_ordered(const Registry *registry, size_t *count) {
    *count = registry->count;
    if (registry->count == 0) return NULL;
    Frame *copy = (Frame *)malloc(registry->count * sizeof(Frame));
    if (copy == NULL) return NULL;
    memcpy(copy, registry->items, registry->count * sizeof(Frame));
    qsort(copy, registry->count, sizeof(Frame), reg_compare);
    return copy;
}

void reg_aggregate(const Registry *registry, int64_t *active, int64_t *retired) {
    *active = 0;
    *retired = 0;
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].status, "active") == 0) *active += 1;
        else *retired += 1;
    }
}

Frame *reg_snapshot(const Registry *registry, size_t *count) {
    return reg_ordered(registry, count);
}

bool reg_restore(Registry *registry, const Frame *frames, size_t count) {
    Frame *copy = NULL;
    if (count > 0) {
        copy = (Frame *)malloc(count * sizeof(Frame));
        if (copy == NULL) return false;
        memcpy(copy, frames, count * sizeof(Frame));
    }
    free(registry->items);
    registry->items = copy;
    registry->count = count;
    registry->capacity = count;
    return true;
}
