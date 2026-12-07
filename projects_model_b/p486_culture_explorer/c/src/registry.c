#include "common.h"

static int compare_id(const void *left, const void *right) {
    const DomItem *a = (const DomItem *)left;
    const DomItem *b = (const DomItem *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    registry->data = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->data);
    registry->data = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

DomItem *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->data[index].id, id) == 0) {
            return &registry->data[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const DomItem *item) {
    if (reg_get(registry, item->id) != NULL) {
        return false;
    }
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        DomItem *grown = realloc(registry->data, (size_t)next * sizeof(DomItem));
        if (grown == NULL) {
            return false;
        }
        registry->data = grown;
        registry->capacity = next;
    }
    registry->data[registry->count] = *item;
    registry->count += 1;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->data[index].id, id) == 0) {
            int tail = registry->count - index - 1;
            if (tail > 0) {
                memmove(&registry->data[index], &registry->data[index + 1],
                    (size_t)tail * sizeof(DomItem));
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_copy_image(Registry *registry, DomItem **image) {
    *image = NULL;
    if (registry->count == 0) {
        return 0;
    }
    DomItem *copy = malloc((size_t)registry->count * sizeof(DomItem));
    if (copy == NULL) {
        return -1;
    }
    memcpy(copy, registry->data, (size_t)registry->count * sizeof(DomItem));
    *image = copy;
    return registry->count;
}

void reg_load(Registry *registry, DomItem *image, int count) {
    free(registry->data);
    registry->data = image;
    registry->count = count;
    registry->capacity = count;
}

int reg_culture_count(const Registry *registry) {
    int total = 0;
    for (int index = 0; index < registry->count; index += 1) {
        bool seen = false;
        for (int prior = 0; prior < index; prior += 1) {
            if (strcmp(registry->data[prior].culture,
                    registry->data[index].culture) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            total += 1;
        }
    }
    return total;
}

int reg_collect(const Registry *registry, DomItem **out) {
    *out = NULL;
    if (registry->count == 0) {
        return 0;
    }
    DomItem *copy = malloc((size_t)registry->count * sizeof(DomItem));
    if (copy == NULL) {
        return -1;
    }
    memcpy(copy, registry->data, (size_t)registry->count * sizeof(DomItem));
    qsort(copy, (size_t)registry->count, sizeof(DomItem), compare_id);
    *out = copy;
    return registry->count;
}
