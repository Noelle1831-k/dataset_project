#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; ++index) {
        snap_free(&journal->items[index]);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, const Registry *registry) {
    Snapshot snapshot;
    StatusCode status = reg_snapshot(registry, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    if (journal->count == journal->capacity) {
        size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *items = (Snapshot *)realloc(
            journal->items, capacity * sizeof(Snapshot));
        if (items == NULL) {
            snap_free(&snapshot);
            return ST_LIMIT;
        }
        journal->items = items;
        journal->capacity = capacity;
    }
    journal->items[journal->count] = snapshot;
    journal->count += 1;
    return ST_OK;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

size_t jrn_rollback(Journal *journal, Registry *registry, size_t steps) {
    size_t applied = steps < journal->count ? steps : journal->count;
    for (size_t index = 0; index < applied; ++index) {
        Snapshot snapshot = journal->items[journal->count - 1];
        journal->count -= 1;
        (void)reg_restore(registry, &snapshot);
        snap_free(&snapshot);
    }
    return applied;
}
