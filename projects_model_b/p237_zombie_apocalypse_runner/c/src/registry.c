#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Runner *reg_get(Registry *reg, const char *rid) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].rid, rid) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Runner *runner) {
    if (reg_get(reg, runner->rid) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->count >= MAX_RUNNERS) {
        return ST_EMPTY;
    }
    reg->items[reg->count] = *runner;
    reg->count += 1;
    return ST_OK;
}

StatusCounts reg_counts(const Registry *reg) {
    StatusCounts counts = {0, 0, 0};
    for (int index = 0; index < reg->count; ++index) {
        const Runner *runner = &reg->items[index];
        if (strcmp(runner->status, "ACTIVE") == 0) {
            counts.active += 1;
        } else if (strcmp(runner->status, "DOWNED") == 0) {
            counts.downed += 1;
        } else {
            counts.extracted += 1;
        }
    }
    return counts;
}

Snapshot reg_snapshot(const Registry *reg) {
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    snapshot.tick = reg->tick;
    if (reg->count > 0) {
        memcpy(snapshot.runners, reg->items, sizeof(Runner) * (size_t)reg->count);
    }
    snapshot.count = reg->count;
    return snapshot;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    memset(reg, 0, sizeof(*reg));
    reg->tick = snap->tick;
    if (snap->count > 0) {
        memcpy(reg->items, snap->runners, sizeof(Runner) * (size_t)snap->count);
    }
    reg->count = snap->count;
}
