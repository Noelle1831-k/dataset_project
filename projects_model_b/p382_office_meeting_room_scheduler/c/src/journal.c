#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const Registry *registry) {
    /* Keep the newest reversible points; the oldest snapshot is evicted. */
    if (journal->count < MAX_HISTORY) {
        journal->snapshots[journal->count] = *registry;
        journal->count++;
        return;
    }
    memmove(&journal->snapshots[0], &journal->snapshots[1],
            (size_t)(MAX_HISTORY - 1) * sizeof(Registry));
    journal->snapshots[MAX_HISTORY - 1] = *registry;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *registry) {
    /* Validate requested depth before replacing any live state. */
    int index = 0;
    if (steps <= 0) {
        return ST_RANGE;
    }
    if (journal->count == 0) {
        return ST_STATE;
    }
    if (steps > journal->count) {
        return ST_RANGE;
    }
    index = journal->count - (int)steps;
    *registry = journal->snapshots[index];
    journal->count = index;
    return ST_OK;
}
