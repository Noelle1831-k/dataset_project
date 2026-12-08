#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

bool reg_has(const Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_tick(const Registry *registry) {
    return registry->tick;
}

int64_t reg_bump_tick(Registry *registry) {
    registry->tick += 1;
    return registry->tick;
}

ErrorRecord *reg_get(Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const ErrorRecord *record) {
    if (registry->count >= LOG_MAX_RECORDS) {
        return ST_RANGE;
    }
    if (reg_has(registry, record->id)) {
        return ST_DUPLICATE;
    }
    registry->items[registry->count] = *record;
    registry->count += 1;
    return ST_OK;
}

int reg_project_total(const Registry *registry) {
    int total = 0;
    int index;
    for (index = 0; index < registry->count; ++index) {
        int prior;
        int seen = 0;
        for (prior = 0; prior < index; ++prior) {
            if (strcmp(registry->items[prior].project, registry->items[index].project) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            total += 1;
        }
    }
    return total;
}

Snapshot reg_snapshot(const Registry *registry, StatusCode *status) {
    Snapshot snapshot;
    int index;
    snapshot.tick = registry->tick;
    snapshot.count = registry->count;
    snapshot.records = NULL;
    if (registry->count > 0) {
        snapshot.records = (ErrorRecord *)malloc(sizeof(ErrorRecord) * (size_t)registry->count);
        if (snapshot.records == NULL) {
            snapshot.count = 0;
            *status = ST_BAD_ARG;
            return snapshot;
        }
        for (index = 0; index < registry->count; ++index) {
            snapshot.records[index] = registry->items[index];
        }
    }
    *status = ST_OK;
    return snapshot;
}

void reg_snapshot_free(Snapshot *snapshot) {
    free(snapshot->records);
    snapshot->records = NULL;
    snapshot->count = 0;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    int index;
    registry->count = snapshot->count;
    registry->tick = snapshot->tick;
    for (index = 0; index < snapshot->count; ++index) {
        registry->items[index] = snapshot->records[index];
    }
}
