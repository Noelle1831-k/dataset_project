#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->checkpoints = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(JournalLog *journal) {
    for (int index = 0; index < journal->count; index++) {
        reg_free_snapshot(&journal->checkpoints[index]);
    }
    free(journal->checkpoints);
    journal->checkpoints = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(JournalLog *journal, const Registry *registry) {
    if (journal->count >= journal->capacity) {
        int next_capacity = journal->capacity == 0 ? 16 : journal->capacity * 2;
        Snapshot *next = (Snapshot *)realloc(journal->checkpoints,
                                             (size_t)next_capacity * sizeof(Snapshot));
        if (next == NULL) {
            return ST_INTERNAL;
        }
        journal->checkpoints = next;
        journal->capacity = next_capacity;
    }
    Snapshot snapshot;
    StatusCode status = reg_snapshot(registry, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    journal->checkpoints[journal->count] = snapshot;
    journal->count++;
    return ST_OK;
}

int jrn_size(const JournalLog *journal) {
    return journal->count;
}

StatusCode jrn_peek(const JournalLog *journal, int steps) {
    if (steps < 0) {
        return ST_RANGE;
    }
    if (steps > journal->count) {
        return ST_HISTORY;
    }
    return ST_OK;
}

StatusCode jrn_pop(JournalLog *journal, Snapshot *snapshot) {
    if (journal->count == 0) {
        return ST_HISTORY;
    }
    journal->count--;
    *snapshot = journal->checkpoints[journal->count];
    return ST_OK;
}
