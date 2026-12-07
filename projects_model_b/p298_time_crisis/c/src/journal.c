#include "common.h"

StatusCode jrn_init(Journal *journal, int limit) {
    journal->entries = NULL;
    journal->depth = 0;
    journal->limit = limit;
    if (limit <= 0) return ST_BAD_ARG;
    journal->entries = (Snapshot *)calloc((size_t)limit, sizeof(Snapshot));
    if (journal->entries == NULL) return ST_CAPACITY;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->depth = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

bool jrn_capture(Journal *journal, const Registry *registry) {
    if (journal->depth >= journal->limit) return false;
    reg_snapshot(registry, &journal->entries[journal->depth]);
    journal->depth++;
    return true;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int *history) {
    if (steps <= 0 || steps > journal->depth) return ST_EMPTY;
    int index = journal->depth - (int)steps;
    reg_restore(registry, &journal->entries[index]);
    journal->depth = index;
    *history = index;
    return ST_OK;
}
