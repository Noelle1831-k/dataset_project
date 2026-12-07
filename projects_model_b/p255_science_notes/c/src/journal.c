#include "common.h"

int jrn_depth(const Journal *journal) {
    return journal->length;
}

void jrn_record(Journal *journal, const Registry *reg) {
    if (journal->length == JOURNAL_DEPTH) {
        journal->states[journal->start] = *reg;
        journal->start = (journal->start + 1) % JOURNAL_DEPTH;
    } else {
        int slot = (journal->start + journal->length) % JOURNAL_DEPTH;
        journal->states[slot] = *reg;
        journal->length++;
    }
}

int jrn_rollback(Journal *journal, Registry *reg, int steps) {
    int depth = jrn_depth(journal);
    int count = steps < depth ? steps : depth;
    if (count <= 0) return 0;
    int target = (journal->start + depth - count) % JOURNAL_DEPTH;
    *reg = journal->states[target];
    journal->length -= count;
    if (journal->length == 0) journal->start = 0;
    return count;
}
