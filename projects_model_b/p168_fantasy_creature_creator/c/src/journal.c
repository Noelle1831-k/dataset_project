#include "common.h"

void jrn_init(JournalLog *journal, int max_depth) {
    journal->depth = 0;
    journal->max_depth = max_depth > JOURNAL_DEPTH ? JOURNAL_DEPTH : max_depth;
}

void jrn_record(JournalLog *journal, const Snapshot *state) {
    if (journal->max_depth <= 0) {
        return;
    }
    if (journal->depth >= journal->max_depth) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(journal->depth - 1) * sizeof(Snapshot));
        journal->depth -= 1;
    }
    journal->entries[journal->depth] = *state;
    journal->depth += 1;
}

int jrn_depth(const JournalLog *journal) {
    return journal->depth;
}

int jrn_undo(JournalLog *journal, Registry *reg, int64_t steps) {
    int undone = 0;
    while (steps > 0 && journal->depth > 0) {
        journal->depth -= 1;
        reg_restore(reg, &journal->entries[journal->depth]);
        undone += 1;
        steps -= 1;
    }
    return undone;
}
