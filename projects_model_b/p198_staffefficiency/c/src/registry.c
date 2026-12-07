#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    reg_init(registry);
}

Employee *reg_find(Registry *registry, const char *ident) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int reg_add(Registry *registry, const Employee *employee) {
    Employee *grown;
    size_t capacity;
    if (reg_find(registry, employee->ident) != NULL) {
        return 0;
    }
    if (registry->count == registry->capacity) {
        capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
        grown = (Employee *)realloc(registry->items, capacity * sizeof(Employee));
        if (grown == NULL) {
            return -1;
        }
        registry->items = grown;
        registry->capacity = capacity;
    }
    registry->items[registry->count++] = *employee;
    return 1;
}

int reg_snapshot(const Registry *registry, Employee **out, size_t *count) {
    Employee *copy = NULL;
    if (registry->count > 0) {
        copy = (Employee *)malloc(registry->count * sizeof(Employee));
        if (copy == NULL) {
            return 0;
        }
        memcpy(copy, registry->items, registry->count * sizeof(Employee));
    }
    *out = copy;
    *count = registry->count;
    return 1;
}

int reg_restore(Registry *registry, const Employee *saved, size_t count) {
    Employee *fresh = NULL;
    if (count > 0) {
        fresh = (Employee *)malloc(count * sizeof(Employee));
        if (fresh == NULL) {
            return 0;
        }
        memcpy(fresh, saved, count * sizeof(Employee));
    }
    free(registry->items);
    registry->items = fresh;
    registry->count = count;
    registry->capacity = count;
    return 1;
}
