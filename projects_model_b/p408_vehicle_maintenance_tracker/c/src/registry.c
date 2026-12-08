#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

Vehicle *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Vehicle *reg_find_const(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Vehicle *vehicle) {
    if (reg_find(registry, vehicle->id) != NULL) {
        return ST_EXISTS;
    }
    if (registry->count >= MAX_VEHICLES) {
        return ST_CAPACITY;
    }
    registry->items[registry->count] = *vehicle;
    strncpy(registry->order[registry->count], vehicle->id, ID_LEN - 1);
    registry->order[registry->count][ID_LEN - 1] = '\0';
    registry->count += 1;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *id) {
    int position = -1;
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            position = index;
            break;
        }
    }
    if (position < 0) {
        return false;
    }
    for (int index = position; index + 1 < registry->count; ++index) {
        registry->items[index] = registry->items[index + 1];
        memcpy(registry->order[index], registry->order[index + 1], ID_LEN);
    }
    registry->count -= 1;
    return true;
}

bool reg_replace(Registry *registry, const Vehicle *vehicle) {
    Vehicle *target = reg_find(registry, vehicle->id);
    if (target == NULL) {
        return false;
    }
    *target = *vehicle;
    return true;
}

int reg_values(Registry *registry, Vehicle **out, int capacity) {
    int written = 0;
    for (int index = 0; index < registry->count && written < capacity; ++index) {
        Vehicle *vehicle = reg_find(registry, registry->order[index]);
        if (vehicle != NULL) {
            out[written] = vehicle;
            written += 1;
        }
    }
    return written;
}

int reg_counter(const Registry *registry, int *services, int64_t *cost) {
    *services = 0;
    *cost = 0;
    for (int index = 0; index < registry->count; ++index) {
        *services += registry->items[index].services;
        *cost += registry->items[index].cost;
    }
    return registry->count;
}
