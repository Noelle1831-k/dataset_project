#include "common.h"

static int match_ptr_cmp(const void *left, const void *right) {
    const DomMatch *a = *(const DomMatch *const *)left;
    const DomMatch *b = *(const DomMatch *const *)right;
    return strcmp(a->mid, b->mid);
}

bool reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    registry->created = 0;
    registry->removed = 0;
    return true;
}

void reg_free(Registry *registry) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        free(registry->items[index]);
    }
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_contains(const Registry *registry, const char *mid) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index]->mid, mid) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_add(Registry *registry, const DomMatch *match) {
    DomMatch *copy;
    if (reg_contains(registry, match->mid)) {
        return false;
    }
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        DomMatch **grown = (DomMatch **)realloc(
            registry->items, (size_t)next * sizeof(DomMatch *));
        if (grown == NULL) {
            return false;
        }
        registry->items = grown;
        registry->capacity = next;
    }
    copy = (DomMatch *)malloc(sizeof(DomMatch));
    if (copy == NULL) {
        return false;
    }
    *copy = *match;
    registry->items[registry->count] = copy;
    registry->count += 1;
    registry->created += 1;
    return true;
}

DomMatch *reg_get(Registry *registry, const char *mid) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index]->mid, mid) == 0) {
            return registry->items[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *mid) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index]->mid, mid) == 0) {
            int move;
            free(registry->items[index]);
            for (move = index; move + 1 < registry->count; ++move) {
                registry->items[move] = registry->items[move + 1];
            }
            registry->count -= 1;
            registry->removed += 1;
            return true;
        }
    }
    return false;
}

int reg_size(const Registry *registry) {
    return registry->count;
}

int reg_order(const Registry *registry, DomMatch **out, int capacity) {
    int index;
    int count = registry->count < capacity ? registry->count : capacity;
    for (index = 0; index < count; ++index) {
        out[index] = registry->items[index];
    }
    qsort(out, (size_t)count, sizeof(DomMatch *), match_ptr_cmp);
    return count;
}
