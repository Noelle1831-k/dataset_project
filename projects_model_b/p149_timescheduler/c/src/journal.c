#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; index++) {
        snapshot_free(&journal->items[index]);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

size_t jrn_available(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_remember(Journal *journal, const Registry *registry) {
    Snapshot snapshot;
    StatusCode status = ST_OK;
    if (journal->count == journal->capacity) {
        size_t capacity = journal->capacity == 0 ? HISTORY_INITIAL : journal->capacity * 2;
        Snapshot *items = NULL;
        if (capacity > SIZE_MAX / sizeof(Snapshot)) {
            return ST_INTERNAL;
        }
        items = (Snapshot *)realloc(journal->items, capacity * sizeof(Snapshot));
        if (items == NULL) {
            return ST_INTERNAL;
        }
        journal->items = items;
        journal->capacity = capacity;
    }
    status = reg_snapshot(registry, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    journal->items[journal->count] = snapshot;
    journal->count++;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t count) {
    size_t amount = (size_t)count;
    size_t first = journal->count - amount;
    reg_restore(registry, &journal->items[first]);
    for (size_t index = first; index < journal->count; index++) {
        snapshot_free(&journal->items[index]);
    }
    journal->count = first;
    return ST_OK;
}
