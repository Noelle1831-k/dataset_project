#include "common.h"

bool reg_add(Registry *registry, const Ninja *ninja) {
    if (registry->ninja_count >= MAX_NINJAS) {
        return false;
    }
    registry->ninjas[registry->ninja_count] = *ninja;
    registry->ninja_count += 1;
    return true;
}

Ninja *reg_get(Registry *registry, const char *id) {
    for (int i = 0; i < registry->ninja_count; ++i) {
        if (strcmp(registry->ninjas[i].id, id) == 0) {
            return &registry->ninjas[i];
        }
    }
    return NULL;
}

int reg_all(const Registry *registry, const Ninja **slots, int capacity) {
    int count = 0;
    for (int i = 0; i < registry->ninja_count && count < capacity; ++i) {
        slots[count] = &registry->ninjas[i];
        count += 1;
    }
    for (int i = 1; i < count; ++i) {
        const Ninja *item = slots[i];
        int j = i - 1;
        while (j >= 0 && strcmp(slots[j]->id, item->id) > 0) {
            slots[j + 1] = slots[j];
            j -= 1;
        }
        slots[j + 1] = item;
    }
    return count;
}

Duel *reg_find_duel(Registry *registry, const char *id) {
    for (int i = 0; i < registry->duel_count; ++i) {
        if (strcmp(registry->duels[i].a, id) == 0 || strcmp(registry->duels[i].b, id) == 0) {
            return &registry->duels[i];
        }
    }
    return NULL;
}

void reg_close_duel(Registry *registry, const char *id) {
    for (int i = 0; i < registry->duel_count; ++i) {
        if (strcmp(registry->duels[i].a, id) == 0 || strcmp(registry->duels[i].b, id) == 0) {
            registry->duels[i] = registry->duels[registry->duel_count - 1];
            registry->duel_count -= 1;
            return;
        }
    }
}

void reg_clone(const Registry *registry, Ninja *ninjas, int *ninja_count, Duel *duels, int *duel_count) {
    for (int i = 0; i < registry->ninja_count; ++i) {
        ninjas[i] = registry->ninjas[i];
    }
    for (int i = 0; i < registry->duel_count; ++i) {
        duels[i] = registry->duels[i];
    }
    *ninja_count = registry->ninja_count;
    *duel_count = registry->duel_count;
}

void reg_restore(Registry *registry, const Ninja *ninjas, int ninja_count, const Duel *duels, int duel_count) {
    for (int i = 0; i < ninja_count; ++i) {
        registry->ninjas[i] = ninjas[i];
    }
    for (int i = 0; i < duel_count; ++i) {
        registry->duels[i] = duels[i];
    }
    registry->ninja_count = ninja_count;
    registry->duel_count = duel_count;
}
