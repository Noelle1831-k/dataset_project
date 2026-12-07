#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->next_id = 1;
}

Run *reg_create(Registry *registry, int level, int budget) {
    Run *run;
    if (registry->count >= MAX_RUNS) {
        return NULL;
    }
    run = &registry->runs[registry->count];
    dom_create_run(run, registry->next_id, level, budget);
    registry->next_id += 1;
    registry->count += 1;
    return run;
}

Run *reg_find(Registry *registry, int run_id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (registry->runs[index].run_id == run_id) {
            return &registry->runs[index];
        }
    }
    return NULL;
}

void reg_status_counts(const Registry *registry, int *active, int *escaped, int *exhausted) {
    int index;
    *active = 0;
    *escaped = 0;
    *exhausted = 0;
    for (index = 0; index < registry->count; ++index) {
        const char *status = registry->runs[index].status;
        if (strcmp(status, "ACTIVE") == 0) {
            *active += 1;
        } else if (strcmp(status, "ESCAPED") == 0) {
            *escaped += 1;
        } else if (strcmp(status, "EXHAUSTED") == 0) {
            *exhausted += 1;
        }
    }
}
