#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; ++i) {
        free(journal->snaps[i].items);
        journal->snaps[i].items = NULL;
    }
    journal->count = 0;
}

void jrn_record(Journal *journal, Snapshot snapshot) {
    if (journal->count == JRN_DEPTH) {
        free(journal->snaps[0].items);
        memmove(&journal->snaps[0], &journal->snaps[1],
                sizeof(Snapshot) * (size_t)(JRN_DEPTH - 1));
        journal->count -= 1;
    }
    journal->snaps[journal->count] = snapshot;
    journal->count += 1;
}

StatusCode jrn_undo(Journal *journal, int steps, Snapshot *out) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps < 1 || steps > JRN_DEPTH) {
        return ST_RANGE;
    }
    if (steps > journal->count) {
        return ST_RANGE;
    }
    int start = journal->count - steps;
    *out = journal->snaps[start];
    for (int i = start + 1; i < journal->count; ++i) {
        free(journal->snaps[i].items);
    }
    journal->count = start;
    return ST_OK;
}

void jrn_release(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}
