#include "common.h"

void jrn_init(Journal *journal) {
    journal->snapshots = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

int jrn_depth(const Journal *journal) {
    return (int)journal->depth;
}

StatusCode jrn_capture(Journal *journal, const Registry *reg) {
    if (journal->depth == journal->capacity) {
        size_t next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        Registry *grown = realloc(journal->snapshots, next * sizeof(Registry));
        if (grown == NULL) { return ST_RANGE; }
        journal->snapshots = grown;
        journal->capacity = next;
    }
    reg_copy(&journal->snapshots[journal->depth], reg);
    journal->depth++;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps) {
    int64_t i;
    if (steps < 1 || steps > (int64_t)journal->depth) { return ST_RANGE; }
    for (i = 0; i < steps; i++) {
        journal->depth--;
        reg_copy(reg, &journal->snapshots[journal->depth]);
    }
    return ST_OK;
}
