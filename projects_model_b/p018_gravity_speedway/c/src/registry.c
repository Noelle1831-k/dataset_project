#include "common.h"

bool reg_add(Registry *registry, const Racer *racer) {
    if (registry->count >= MAX_RACERS) {
        return false;
    }
    int position = registry->count;
    while (position > 0 &&
           strcmp(registry->racers[position - 1].id, racer->id) > 0) {
        registry->racers[position] = registry->racers[position - 1];
        position--;
    }
    registry->racers[position] = *racer;
    registry->count++;
    registry->sequence++;
    return true;
}

Racer *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->racers[index].id, id) == 0) {
            return &registry->racers[index];
        }
    }
    return NULL;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}
