#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

bool reg_put(Registry *registry, const Trip *trip) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].tid, trip->tid) == 0) {
            registry->items[i] = *trip;
            return true;
        }
    }
    if (registry->count >= REG_MAX) {
        return false;
    }
    registry->items[registry->count] = *trip;
    registry->count += 1;
    return true;
}

Trip *reg_find(Registry *registry, const char *tid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].tid, tid) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

const Trip *reg_find_const(const Registry *registry, const char *tid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].tid, tid) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *tid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].tid, tid) == 0) {
            for (int j = i; j + 1 < registry->count; ++j) {
                registry->items[j] = registry->items[j + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count_status(const Registry *registry, int status) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (registry->items[i].status == status) {
            total += 1;
        }
    }
    return total;
}

void reg_status_counts(const Registry *registry, int counts[3]) {
    counts[0] = reg_count_status(registry, 0);
    counts[1] = reg_count_status(registry, 1);
    counts[2] = reg_count_status(registry, 2);
}
