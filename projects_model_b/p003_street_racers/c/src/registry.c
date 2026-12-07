#include "common.h"

void reg_init(Registry *registry, int max_racers) {
    memset(registry, 0, sizeof(*registry));
    registry->max_racers = max_racers;
}

void reg_reset(Registry *registry, int max_racers) {
    registry->max_racers = max_racers;
    registry->count = 0;
    registry->result_count = 0;
}

int reg_limit(const Registry *registry) {
    return registry->max_racers;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

bool reg_add(Registry *registry, const Racer *racer) {
    if (registry->count >= registry->max_racers || registry->count >= SR_MAX_RACERS) {
        return false;
    }
    registry->racers[registry->count] = *racer;
    registry->count += 1;
    return true;
}

Racer *reg_find(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->racers[i].id, id) == 0) {
            return &registry->racers[i];
        }
    }
    return NULL;
}

const Racer *reg_find_const(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->racers[i].id, id) == 0) {
            return &registry->racers[i];
        }
    }
    return NULL;
}

void reg_record(Registry *registry, const Racer *racer, int score, int busted) {
    if (registry->result_count >= SR_MAX_RESULTS) {
        return;
    }
    RaceResult *result = &registry->results[registry->result_count];
    snprintf(result->rid, sizeof(result->rid), "%s", racer->id);
    snprintf(result->klass, sizeof(result->klass), "%s", racer->klass);
    result->score = score;
    result->busted = busted;
    registry->result_count += 1;
}

void reg_snapshot(const Registry *registry, Snapshot *out) {
    out->racer_count = registry->count;
    out->result_count = registry->result_count;
    for (int i = 0; i < registry->count; ++i) {
        out->racers[i] = registry->racers[i];
    }
}

void reg_restore(Registry *registry, const Snapshot *state) {
    registry->count = state->racer_count;
    registry->result_count = state->result_count;
    for (int i = 0; i < state->racer_count; ++i) {
        registry->racers[i] = state->racers[i];
    }
}
