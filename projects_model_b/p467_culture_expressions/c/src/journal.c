#include "common.h"

void jrn_init(Journal *journal) {
    journal->depth = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

bool jrn_empty(const Journal *journal) {
    return journal->depth == 0;
}

int jrn_checkpoint(const Journal *journal) {
    return journal->depth;
}

void jrn_record(Journal *journal, const Registry *reg) {
    int count = 0;
    Expression *copy;
    if (journal->depth >= MAX_JOURNAL) {
        free(journal->frames[0].items);
        memmove(&journal->frames[0], &journal->frames[1],
                (size_t)(MAX_JOURNAL - 1) * sizeof(Snapshot));
        --journal->depth;
    }
    copy = reg_snapshot(reg, &count);
    journal->frames[journal->depth].items = copy;
    journal->frames[journal->depth].count = count;
    ++journal->depth;
}

int jrn_rollback(Journal *journal, Registry *reg, int count) {
    int start = journal->depth - count;
    int i;
    Snapshot chosen = journal->frames[start];
    for (i = start + 1; i < journal->depth; ++i) free(journal->frames[i].items);
    reg_restore(reg, chosen.items, chosen.count);
    free(chosen.items);
    journal->depth = start;
    return count;
}
