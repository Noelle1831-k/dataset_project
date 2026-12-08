#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

bool reg_add(Registry *registry, const Challenge *challenge) {
    if (registry->count >= MAX_CHALLENGES) return false;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].cid, challenge->cid) == 0) return false;
    }
    registry->items[registry->count] = *challenge;
    registry->count += 1;
    return true;
}

int reg_index(const Registry *registry, const char *cid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].cid, cid) == 0) return i;
    }
    return -1;
}

Challenge *reg_get(Registry *registry, const char *cid) {
    const int index = reg_index(registry, cid);
    return index < 0 ? NULL : &registry->items[index];
}

int reg_count_status(const Registry *registry, const char *status) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].status, status) == 0) total += 1;
    }
    return total;
}
