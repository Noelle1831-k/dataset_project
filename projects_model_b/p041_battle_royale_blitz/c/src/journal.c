#include "common.h"

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

StatusCode jrn_record(Journal *journal, const Snapshot *state) {
    if (journal->count >= MAX_HISTORY) {
        memmove(&journal->states[0], &journal->states[1],
                sizeof(Snapshot) * (size_t)(MAX_HISTORY - 1));
        journal->count = MAX_HISTORY - 1;
    }
    journal->states[journal->count] = *state;
    journal->count += 1;
    return ST_OK;
}

int jrn_count(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out) {
    int index;
    if (steps < 1) return ST_RANGE;
    if (journal->count == 0) return ST_EMPTY;
    if (steps > journal->count) return ST_RANGE;
    index = journal->count - (int)steps;
    *out = journal->states[index];
    journal->count = index;
    return ST_OK;
}
