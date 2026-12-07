#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->active_id = -1;
    registry->next_id = 1;
}

Run *reg_create(Registry *registry, int64_t level, int64_t target) {
    Run *run;
    if (registry->count >= MAX_RUNS) {
        return NULL;
    }
    run = &registry->runs[registry->count];
    dom_make_run(run, registry->next_id, level, target);
    registry->next_id++;
    registry->count++;
    registry->active_id = run->id;
    return run;
}

Run *reg_get(Registry *registry, int64_t id) {
    int index;
    for (index = 0; index < registry->count; index++) {
        if (registry->runs[index].id == id) {
            return &registry->runs[index];
        }
    }
    return NULL;
}

Run *reg_active(Registry *registry) {
    if (registry->active_id < 0) {
        return NULL;
    }
    return reg_get(registry, registry->active_id);
}

int64_t reg_abandon_active(Registry *registry) {
    Run *run = reg_active(registry);
    if (run != NULL && strcmp(run->status, "active") == 0) {
        strcpy(run->status, "abandoned");
        return run->id;
    }
    return -1;
}

int reg_total(const Registry *registry) {
    return registry->count;
}

int reg_status_count(const Registry *registry, const char *status) {
    int count = 0;
    int index;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->runs[index].status, status) == 0) {
            count++;
        }
    }
    return count;
}

Run *reg_at(Registry *registry, int index) {
    if (index < 0 || index >= registry->count) {
        return NULL;
    }
    return &registry->runs[index];
}
