#include "common.h"

void jrn_init(Journal *journal) {
    journal->states = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) reg_snapshot_free(&journal->states[index]);
    free(journal->states);
    jrn_init(journal);
}

StatusCode jrn_remember(Journal *journal, const Registry *registry) {
    Snapshot snapshot;
    StatusCode status = reg_snapshot(registry, &snapshot);
    if (status != ST_OK) return status;
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        Snapshot *states = realloc(journal->states, (size_t)next * sizeof(Snapshot));
        if (states == NULL) {
            reg_snapshot_free(&snapshot);
            return ST_EMPTY;
        }
        journal->states = states;
        journal->capacity = next;
    }
    if (journal->count == JOURNAL_LIMIT) {
        reg_snapshot_free(&journal->states[0]);
        memmove(&journal->states[0], &journal->states[1],
                (size_t)(journal->count - 1) * sizeof(Snapshot));
        journal->count -= 1;
    }
    journal->states[journal->count] = snapshot;
    journal->count += 1;
    return ST_OK;
}

void jrn_discard(Journal *journal) {
    if (journal->count > 0) {
        journal->count -= 1;
        reg_snapshot_free(&journal->states[journal->count]);
    }
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int64_t *roads) {
    if (steps <= 0) return ST_BAD_ARG;
    if (steps > journal->count) return ST_NO_HISTORY;
    Snapshot chosen;
    for (int64_t index = 0; index < steps; ++index) {
        journal->count -= 1;
        chosen = journal->states[journal->count];
        if (index + 1 < steps) reg_snapshot_free(&chosen);
    }
    StatusCode status = reg_restore(registry, &chosen);
    reg_snapshot_free(&chosen);
    if (status != ST_OK) return status;
    *roads = reg_counts(registry).total;
    return ST_OK;
}
