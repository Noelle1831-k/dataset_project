#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, const Snapshot *snapshot) {
    if (journal->depth >= journal->capacity) {
        size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->items, next * sizeof(Snapshot));
        if (grown == NULL) {
            return ST_DOMAIN;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    journal->items[journal->depth] = *snapshot;
    journal->depth++;
    return ST_OK;
}

StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out) {
    size_t split;
    if (steps < 1 || steps > 100) {
        return ST_DOMAIN;
    }
    if ((size_t)steps > journal->depth) {
        return ST_ROLLBACK_DEPTH;
    }
    split = journal->depth - (size_t)steps;
    *out = journal->items[split];
    journal->depth = split;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}
