#include "common.h"

static void snapshot_free(Snapshot *snap) {
    free(snap->cases);
    snap->cases = NULL;
    snap->count = 0;
}

void jrn_init(Journal *log) {
    log->length = 0;
}

void jrn_free(Journal *log) {
    for (int index = 0; index < log->length; ++index) {
        snapshot_free(&log->states[index]);
    }
    log->length = 0;
}

void jrn_push(Journal *log, const Registry *reg) {
    if (log->length >= JOURNAL_CAP) {
        snapshot_free(&log->states[0]);
        for (int index = 1; index < JOURNAL_CAP; ++index) {
            log->states[index - 1] = log->states[index];
        }
        log->length = JOURNAL_CAP - 1;
    }
    Snapshot snap;
    snap.count = reg->count;
    snap.cases = NULL;
    if (reg->count > 0) {
        snap.cases = (TestCase *)malloc(sizeof(TestCase) * (size_t)reg->count);
        if (snap.cases == NULL) {
            return;
        }
        memcpy(snap.cases, reg->items, sizeof(TestCase) * (size_t)reg->count);
    }
    log->states[log->length] = snap;
    log->length += 1;
}

int jrn_length(const Journal *log) {
    return log->length;
}

bool jrn_empty(const Journal *log) {
    return log->length == 0;
}

Snapshot jrn_rewind(Journal *log, int steps) {
    int index = log->length - steps;
    Snapshot target = log->states[index];
    for (int probe = index + 1; probe < log->length; ++probe) {
        snapshot_free(&log->states[probe]);
    }
    log->length = index;
    return target;
}
