#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

Racer *reg_find(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Racer *racer, Err *err) {
    if (reg_find(registry, racer->id) != NULL) {
        err_set(err, "DUPLICATE");
        return false;
    }
    if (registry->count >= MAX_RACERS) {
        err_set(err, "CAPACITY");
        return false;
    }
    registry->items[registry->count] = *racer;
    registry->count += 1;
    return true;
}

int reg_size(const Registry *registry) {
    return registry->count;
}

static int compare_racer_id(const void *left, const void *right) {
    const Racer *a = (const Racer *)left;
    const Racer *b = (const Racer *)right;
    return strcmp(a->id, b->id);
}

int reg_all(const Registry *registry, Racer *output, int maximum) {
    int count = registry->count < maximum ? registry->count : maximum;
    memcpy(output, registry->items, sizeof(Racer) * (size_t)count);
    qsort(output, (size_t)count, sizeof(Racer), compare_racer_id);
    return count;
}

int reg_status_count(const Registry *registry, RacerStatus status) {
    int index;
    int count = 0;
    for (index = 0; index < registry->count; ++index) {
        if (registry->items[index].status == status) ++count;
    }
    return count;
}
