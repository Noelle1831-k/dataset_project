#include "common.h"

void reg_init(Registry *registry) {
    registry->rows = NULL;
    registry->size = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->rows);
    registry->rows = NULL;
    registry->size = 0;
    registry->capacity = 0;
}

static bool reg_grow(Registry *registry) {
    if (registry->size < registry->capacity) {
        return true;
    }
    size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
    Learner *rows = realloc(registry->rows, next * sizeof(Learner));
    if (rows == NULL) {
        return false;
    }
    registry->rows = rows;
    registry->capacity = next;
    return true;
}

bool reg_add(Registry *registry, const Learner *learner) {
    if (reg_contains(registry, learner->id)) {
        return false;
    }
    if (!reg_grow(registry)) {
        return false;
    }
    registry->rows[registry->size] = *learner;
    registry->size += 1;
    return true;
}

Learner *reg_get(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->size; ++index) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            return &registry->rows[index];
        }
    }
    return NULL;
}

const Learner *reg_get_const(const Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->size; ++index) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            return &registry->rows[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    return reg_get_const(registry, id) != NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->size; ++index) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            if (index + 1 < registry->size) {
                memmove(&registry->rows[index], &registry->rows[index + 1],
                        (registry->size - index - 1) * sizeof(Learner));
            }
            registry->size -= 1;
            return true;
        }
    }
    return false;
}

void reg_replace(Registry *registry, const Learner *learner) {
    Learner *existing = reg_get(registry, learner->id);
    if (existing != NULL) {
        *existing = *learner;
        return;
    }
    reg_add(registry, learner);
}

Learner **reg_pointers(const Registry *registry, size_t *count) {
    *count = registry->size;
    if (registry->size == 0) {
        return NULL;
    }
    Learner **rows = malloc(registry->size * sizeof(Learner *));
    if (rows == NULL) {
        *count = 0;
        return NULL;
    }
    for (size_t index = 0; index < registry->size; ++index) {
        rows[index] = (Learner *)&registry->rows[index];
    }
    return rows;
}
