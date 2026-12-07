#include "common.h"

int reg_count(const Registry *registry) {
    return registry->count;
}

bool reg_add(Registry *registry, const Book *book) {
    if (registry->count >= MAX_BOOKS) return false;
    registry->books[registry->count++] = *book;
    return true;
}

Book *reg_get(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->books[i].id, id) == 0) return &registry->books[i];
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->books[i].id, id) == 0) {
            for (int j = i + 1; j < registry->count; j++) {
                registry->books[j - 1] = registry->books[j];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

bool reg_restore(Registry *registry, const Book *book) {
    Book *existing = reg_get(registry, book->id);
    if (existing != NULL) {
        *existing = *book;
        return true;
    }
    return reg_add(registry, book);
}
