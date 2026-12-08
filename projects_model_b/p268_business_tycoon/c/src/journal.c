#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

StatusCode jrn_record(Journal *journal, const State *state) {
    if (journal->count >= JOURNAL_LIMIT) {
        return ST_LIMIT;
    }
    dom_snapshot(state, &journal->items[journal->count]);
    ++journal->count;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, Snapshot *restored) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps > (int64_t)journal->count) {
        return ST_RANGE;
    }
    int index = journal->count - (int)steps;
    *restored = journal->items[index];
    journal->count = index;
    return ST_OK;
}

void jrn_clear(Journal *journal) {
    journal->count = 0;
}
