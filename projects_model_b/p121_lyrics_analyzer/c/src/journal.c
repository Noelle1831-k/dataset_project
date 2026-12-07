#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof *journal);
}

void jrn_record(Journal *journal, const Registry *reg) {
    Registry *snapshot;
    if (journal->depth >= JOURNAL_LIMIT) {
        reg_free(journal->entries[0]);
        memmove(journal->entries, journal->entries + 1,
                (JOURNAL_LIMIT - 1) * sizeof(Registry *));
        journal->depth--;
    }
    snapshot = reg_snapshot(reg);
    if (snapshot == NULL) {
        return;
    }
    journal->entries[journal->depth] = snapshot;
    journal->depth++;
}

size_t jrn_depth(const Journal *journal) {
    return journal->depth;
}

StatusCode jrn_rollback(Journal *journal, size_t steps, Registry **out) {
    size_t keep;
    size_t i;
    if (steps == 0 || steps > journal->depth) {
        return ST_BAD_ARG;
    }
    keep = journal->depth - steps;
    *out = journal->entries[keep];
    for (i = keep + 1; i < journal->depth; i++) {
        reg_free(journal->entries[i]);
    }
    journal->depth = keep;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    size_t i;
    for (i = 0; i < journal->depth; i++) {
        reg_free(journal->entries[i]);
    }
    journal->depth = 0;
}
