#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0U;
    journal->capacity = 0U;
}

void jrn_clear(Journal *journal) {
    journal->count = 0U;
}

void jrn_record(Journal *journal, const Snapshot *snapshot) {
    if (journal->count >= (size_t)MAX_SNAPSHOTS) {
        memmove(journal->items, journal->items + 1,
                (journal->count - 1U) * sizeof(Snapshot));
        --journal->count;
    }
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0U ? 16U : journal->capacity * 2U;
        Snapshot *grown;
        if (next > (size_t)MAX_SNAPSHOTS) {
            next = (size_t)MAX_SNAPSHOTS;
        }
        grown = (Snapshot *)realloc(journal->items, next * sizeof(Snapshot));
        if (grown == NULL) {
            return;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    journal->items[journal->count] = *snapshot;
    ++journal->count;
}

bool jrn_restore(Journal *journal, Registry *registry) {
    if (journal->count == 0U) {
        return false;
    }
    --journal->count;
    reg_restore(registry, &journal->items[journal->count]);
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0U;
    journal->capacity = 0U;
}
