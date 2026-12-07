#include "common.h"

void jrn_init(Journal *journal) {
    journal->head = 0;
    journal->count = 0;
}

void jrn_clear(Journal *journal) {
    journal->head = 0;
    journal->count = 0;
}

void jrn_record(Journal *journal, const Registry *registry) {
    RacerList snapshot;
    reg_sorted(registry, &snapshot);
    if (journal->count < DRC_JOURNAL_CAP) {
        int slot = (journal->head + journal->count) % DRC_JOURNAL_CAP;
        journal->entries[slot] = snapshot;
        journal->count += 1;
    } else {
        journal->entries[journal->head] = snapshot;
        journal->head = (journal->head + 1) % DRC_JOURNAL_CAP;
    }
}

bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int drop;
    int slot;
    if (steps <= 0 || steps >= (int64_t)journal->count) {
        return false;
    }
    drop = (int)steps;
    slot = (journal->head + (journal->count - 1 - drop)) % DRC_JOURNAL_CAP;
    reg_restore(registry, &journal->entries[slot]);
    journal->count -= drop;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
