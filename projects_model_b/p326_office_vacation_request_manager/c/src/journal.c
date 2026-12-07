#include "common.h"

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count >= MAX_JOURNAL) {
        for (size_t i = 1; i < journal->count; ++i) {
            journal->snapshots[i - 1] = journal->snapshots[i];
        }
        journal->count--;
    }
    journal->snapshots[journal->count] = *registry;
    journal->count++;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *registry) {
    const size_t available = jrn_depth(journal);
    if (steps <= 0 || (size_t)steps > available) return ST_EMPTY;
    const size_t index = available - (size_t)steps;
    *registry = journal->snapshots[index];
    journal->count = index;
    return ST_OK;
}
