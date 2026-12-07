#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; index++) {
        free(journal->frames[index].items);
    }
    free(journal->frames);
    jrn_init(journal);
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_record(Journal *journal, const Registry *registry) {
    Snapshot snapshot;
    Snapshot *grown;
    size_t capacity;
    snapshot.items = NULL;
    snapshot.count = registry->count;
    if (registry->count > 0) {
        snapshot.items = (Item *)malloc(registry->count * sizeof(Item));
        if (snapshot.items == NULL) {
            return ST_INTERNAL;
        }
        memcpy(snapshot.items, registry->rows, registry->count * sizeof(Item));
    }
    if (journal->count == journal->capacity) {
        capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        grown = (Snapshot *)realloc(journal->frames, capacity * sizeof(Snapshot));
        if (grown == NULL) {
            free(snapshot.items);
            return ST_INTERNAL;
        }
        journal->frames = grown;
        journal->capacity = capacity;
    }
    journal->frames[journal->count++] = snapshot;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int *applied) {
    size_t replay;
    size_t position;
    StatusCode status;
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps < 1) {
        return ST_BAD_ARG;
    }
    replay = steps > (int64_t)journal->count ? journal->count : (size_t)steps;
    position = journal->count - replay;
    status = reg_restore(registry, journal->frames[position].items,
                         journal->frames[position].count);
    if (status != ST_OK) {
        return status;
    }
    for (size_t index = position; index < journal->count; index++) {
        free(journal->frames[index].items);
    }
    journal->count = position;
    *applied = (int)replay;
    return ST_OK;
}
