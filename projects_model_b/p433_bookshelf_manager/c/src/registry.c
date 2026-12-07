#include "common.h"

static bool reserve_books(Registry *registry, size_t needed) {
    Book *grown;
    size_t capacity;
    if (needed <= registry->capacity) return true;
    capacity = registry->capacity == 0 ? 8 : registry->capacity;
    while (capacity < needed) capacity *= 2;
    grown = (Book *)realloc(registry->items, capacity * sizeof(Book));
    if (grown == NULL) return false;
    registry->items = grown;
    registry->capacity = capacity;
    return true;
}

Registry *reg_create(void) {
    Registry *registry = (Registry *)calloc(1, sizeof(Registry));
    return registry;
}

void reg_free(Registry *registry) {
    if (registry == NULL) return;
    free(registry->items);
    free(registry);
}

Book *reg_find(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_contains(Registry *registry, const char *id) {
    return reg_find(registry, id) != NULL;
}

bool reg_add(Registry *registry, const Book *book) {
    if (reg_contains(registry, book->id)) return false;
    if (!reserve_books(registry, registry->count + 1)) return false;
    registry->items[registry->count++] = *book;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            if (index + 1 < registry->count) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (registry->count - index - 1) * sizeof(Book));
            }
            --registry->count;
            return true;
        }
    }
    return false;
}

void reg_restore(Registry *registry, const char *id, bool had, const Book *previous) {
    reg_remove(registry, id);
    if (had && previous != NULL) {
        reg_add(registry, previous);
    }
}

size_t reg_count(Registry *registry) {
    return registry->count;
}

static int compare_book_id(const void *left, const void *right) {
    const Book *a = (const Book *)left;
    const Book *b = (const Book *)right;
    return strcmp(a->id, b->id);
}

Book *reg_all(Registry *registry, size_t *count) {
    Book *copy;
    size_t bytes;
    *count = registry->count;
    if (registry->count == 0) return NULL;
    bytes = registry->count * sizeof(Book);
    copy = (Book *)malloc(bytes);
    if (copy == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(copy, registry->items, bytes);
    qsort(copy, registry->count, sizeof(Book), compare_book_id);
    return copy;
}

size_t reg_shelf_count(Registry *registry, const char *shelf) {
    size_t index;
    size_t count = 0;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].shelf, shelf) == 0) ++count;
    }
    return count;
}

size_t reg_distinct_shelves(Registry *registry) {
    size_t index;
    size_t earlier;
    size_t count = 0;
    for (index = 0; index < registry->count; ++index) {
        const char *shelf = registry->items[index].shelf;
        bool seen = false;
        for (earlier = 0; earlier < index; ++earlier) {
            if (strcmp(registry->items[earlier].shelf, shelf) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) ++count;
    }
    return count;
}
