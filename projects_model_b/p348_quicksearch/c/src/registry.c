#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

bool reg_add(Registry *registry, const Book *book) {
    if (registry->count >= REG_MAX_BOOKS) {
        return false;
    }
    registry->books[registry->count] = *book;
    registry->count += 1;
    return true;
}

bool reg_contains(const Registry *registry, int64_t book_id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (registry->books[index].id == book_id) {
            return true;
        }
    }
    return false;
}

const Book *reg_get(const Registry *registry, int64_t book_id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (registry->books[index].id == book_id) {
            return &registry->books[index];
        }
    }
    return NULL;
}

bool reg_replace(Registry *registry, const Book *book) {
    for (int index = 0; index < registry->count; index += 1) {
        if (registry->books[index].id == book->id) {
            registry->books[index] = *book;
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, int64_t book_id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (registry->books[index].id == book_id) {
            for (int shift = index; shift + 1 < registry->count; shift += 1) {
                registry->books[shift] = registry->books[shift + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

const Book *reg_data(const Registry *registry) {
    return registry->books;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

void reg_restore(Registry *registry, const Book *books, int count) {
    if (count < 0) {
        count = 0;
    }
    if (count > REG_MAX_BOOKS) {
        count = REG_MAX_BOOKS;
    }
    if (count > 0 && books != NULL) {
        memcpy(registry->books, books, sizeof(Book) * (size_t)count);
    }
    registry->count = count;
}
