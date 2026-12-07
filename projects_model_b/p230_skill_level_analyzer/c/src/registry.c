#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

const Skill *reg_find(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_exists(const Registry *registry, const char *id) {
    return reg_find(registry, id) != NULL;
}

bool reg_add(Registry *registry, const Skill *skill) {
    if (registry->count >= MAX_SKILLS || reg_exists(registry, skill->id)) {
        return false;
    }
    registry->items[registry->count] = *skill;
    registry->count += 1;
    return true;
}

bool reg_put(Registry *registry, const Skill *skill) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, skill->id) == 0) {
            registry->items[i] = *skill;
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            for (int j = i + 1; j < registry->count; j++) {
                registry->items[j - 1] = registry->items[j];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

void reg_snapshot(const Registry *registry, Snapshot *out) {
    out->count = registry->count;
    for (int i = 0; i < registry->count; i++) {
        out->items[i] = registry->items[i];
    }
}

void reg_restore(Registry *registry, const Snapshot *state) {
    registry->count = state->count;
    for (int i = 0; i < state->count; i++) {
        registry->items[i] = state->items[i];
    }
}

Bands reg_bands(const Registry *registry) {
    Bands bands = {0, 0, 0};
    for (int i = 0; i < registry->count; i++) {
        int64_t score = dom_score_skill(&registry->items[i]);
        if (score <= 350) {
            bands.ready += 1;
        } else if (score <= 650) {
            bands.training += 1;
        } else {
            bands.blocked += 1;
        }
    }
    return bands;
}
