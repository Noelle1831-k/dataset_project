#include "common.h"

void jrn_init(Journal *journal, const Registry *reg) {
    journal->count = 0;
    jrn_commit(journal, reg);
}

void jrn_commit(Journal *journal, const Registry *reg) {
    if (journal->count < MAX_SNAPS) {
        journal->states[journal->count++] = *reg;
    }
}

int64_t jrn_depth(const Journal *journal) {
    return journal->count > 0 ? (int64_t)journal->count - 1 : 0;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *remaining) {
    if (steps < 1) return ST_BAD_ARG;
    int64_t depth = jrn_depth(journal);
    if (steps > depth) return ST_BAD_ARG;
    int64_t target = (int64_t)journal->count - 1 - steps;
    *reg = journal->states[target];
    journal->count = (int)(target + 1);
    *remaining = target;
    return ST_OK;
}
