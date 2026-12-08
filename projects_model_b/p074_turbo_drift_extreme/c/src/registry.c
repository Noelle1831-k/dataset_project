#include "common.h"

static int reg_locate(const Registry *registry, const char *id, bool *found) {
    int position = 0;
    *found = false;
    while (position < registry->count && strcmp(registry->items[position].id, id) < 0) {
        position++;
    }
    if (position < registry->count && strcmp(registry->items[position].id, id) == 0) {
        *found = true;
    }
    return position;
}

bool reg_add(Registry *registry, const Driver *driver) {
    bool found;
    int position;
    if (registry->count >= REG_MAX) {
        return false;
    }
    position = reg_locate(registry, driver->id, &found);
    if (found) {
        return false;
    }
    for (int index = registry->count; index > position; index--) {
        registry->items[index] = registry->items[index - 1];
    }
    registry->items[position] = *driver;
    registry->count++;
    return true;
}

Driver *reg_find(Registry *registry, const char *id) {
    bool found;
    int position = reg_locate(registry, id, &found);
    return found ? &registry->items[position] : NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    bool found;
    int position = reg_locate(registry, id, &found);
    if (!found) {
        return false;
    }
    for (int index = position; index + 1 < registry->count; index++) {
        registry->items[index] = registry->items[index + 1];
    }
    registry->count--;
    return true;
}

bool reg_restore(Registry *registry, const Driver *driver) {
    bool found;
    int position = reg_locate(registry, driver->id, &found);
    if (found) {
        registry->items[position] = *driver;
        return true;
    }
    return reg_add(registry, driver);
}

int reg_copy(const Registry *registry, Driver *output, int capacity) {
    int amount = registry->count < capacity ? registry->count : capacity;
    for (int index = 0; index < amount; index++) {
        output[index] = registry->items[index];
    }
    return amount;
}

int64_t reg_total_runs(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; index++) {
        total += registry->items[index].runs;
    }
    return total;
}
