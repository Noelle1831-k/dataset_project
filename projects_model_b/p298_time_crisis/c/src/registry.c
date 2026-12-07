#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

bool reg_contains(const Registry *registry, int64_t id) {
    for (int index = 0; index < registry->count; index++) {
        if (registry->agents[index].id == id) return true;
    }
    return false;
}

Agent *reg_get(Registry *registry, int64_t id) {
    for (int index = 0; index < registry->count; index++) {
        if (registry->agents[index].id == id) return &registry->agents[index];
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Agent *agent) {
    if (reg_contains(registry, agent->id)) return ST_DUPLICATE;
    if (registry->count >= MAX_AGENTS) return ST_CAPACITY;
    registry->agents[registry->count] = *agent;
    registry->count++;
    return ST_OK;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->count = registry->count;
    for (int index = 0; index < registry->count; index++) {
        snapshot->agents[index] = registry->agents[index];
    }
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->count = snapshot->count;
    for (int index = 0; index < snapshot->count; index++) {
        registry->agents[index] = snapshot->agents[index];
    }
}

void reg_status_counts(const Registry *registry, int64_t *active,
                       int64_t *alert, int64_t *critical) {
    *active = 0;
    *alert = 0;
    *critical = 0;
    for (int index = 0; index < registry->count; index++) {
        const char *status = registry->agents[index].status;
        if (strcmp(status, "active") == 0) *active += 1;
        else if (strcmp(status, "alert") == 0) *alert += 1;
        else if (strcmp(status, "critical") == 0) *critical += 1;
    }
}
