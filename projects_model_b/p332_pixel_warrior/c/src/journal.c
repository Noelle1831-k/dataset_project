#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_dispose(Journal *journal) {
    free(journal->entries);
    jrn_init(journal);
}

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

static bool jrn_reserve(Journal *journal) {
    Snapshot *grown = NULL;
    int capacity = 0;
    if (journal->count < journal->capacity) {
        return true;
    }
    capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    grown = (Snapshot *)realloc(journal->entries, sizeof(Snapshot) * (size_t)capacity);
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->capacity = capacity;
    return true;
}

bool jrn_record(Journal *journal, const RunState *state, const Registry *registry) {
    Snapshot *slot = NULL;
    if (!jrn_reserve(journal)) {
        return false;
    }
    slot = &journal->entries[journal->count];
    slot->state = *state;
    reg_snapshot(registry, slot->items, &slot->count);
    journal->count += 1;
    return true;
}

bool jrn_rollback(Journal *journal, int64_t steps, Snapshot *out) {
    int index = 0;
    if (steps < 1 || steps > (int64_t)journal->count) {
        return false;
    }
    index = journal->count - (int)steps;
    *out = journal->entries[index];
    journal->count = index;
    return true;
}
