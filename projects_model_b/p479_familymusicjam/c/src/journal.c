#include "common.h"

void jrn_init(JournalLog *log) {
    log->snapshots = NULL;
    log->count = 0;
    log->capacity = 0;
    log->revisions = 0;
}

void jrn_free(JournalLog *log) {
    for (int i = 0; i < log->count; i += 1) {
        free(log->snapshots[i].tracks);
    }
    free(log->snapshots);
    jrn_init(log);
}

bool jrn_push(JournalLog *log, Snapshot snapshot) {
    if (log->count >= log->capacity) {
        const int capacity = log->capacity == 0 ? 16 : log->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(log->snapshots, (size_t)capacity * sizeof(Snapshot));
        if (grown == NULL) {
            return false;
        }
        log->snapshots = grown;
        log->capacity = capacity;
    }
    log->snapshots[log->count] = snapshot;
    log->count += 1;
    log->revisions += 1;
    return true;
}

int jrn_depth(const JournalLog *log) {
    return log->count;
}

int64_t jrn_revisions(const JournalLog *log) {
    return log->revisions;
}

bool jrn_rewind(JournalLog *log, int steps, Snapshot *out) {
    if (steps <= 0 || steps > log->count) {
        return false;
    }
    for (int i = 0; i < steps; i += 1) {
        const Snapshot popped = log->snapshots[log->count - 1];
        log->count -= 1;
        if (i + 1 == steps) {
            *out = popped;
        } else {
            free(popped.tracks);
        }
    }
    return true;
}
