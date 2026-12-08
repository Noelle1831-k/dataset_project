#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->snaps = (RegSnapshot *)calloc((size_t)MAX_VERSIONS, sizeof(RegSnapshot));
    if (journal->snaps == NULL) {
        journal->count = 0;
        return ST_LIMIT;
    }
    journal->count = 1;
    journal->snaps[0].count = 0;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->snaps);
    journal->snaps = NULL;
    journal->count = 0;
}

int jrn_version(const Journal *journal) {
    return journal->count - 1;
}

bool jrn_can_record(const Journal *journal) {
    return journal->count < MAX_VERSIONS;
}

StatusCode jrn_record(Journal *journal, const Registry *reg) {
    RegSnapshot *snap;
    if (!jrn_can_record(journal)) {
        return ST_LIMIT;
    }
    snap = &journal->snaps[journal->count];
    snap->count = reg->count;
    if (reg->count > 0) {
        memcpy(snap->tasks, reg->tasks, sizeof(DomTask) * (size_t)reg->count);
    }
    ++journal->count;
    return ST_OK;
}

StatusCode jrn_restore(const Journal *journal, int target, Registry *reg) {
    const RegSnapshot *snap;
    if (target < 0 || target >= journal->count) {
        return ST_BAD_ARG;
    }
    snap = &journal->snaps[target];
    reg->count = snap->count;
    if (snap->count > 0) {
        memcpy(reg->tasks, snap->tasks, sizeof(DomTask) * (size_t)snap->count);
    }
    return ST_OK;
}
