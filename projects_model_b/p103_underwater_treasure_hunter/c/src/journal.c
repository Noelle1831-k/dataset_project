#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_clear(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_record(Journal *journal, const Expedition *state) {
    if (journal->count >= journal->capacity) {
        int next_capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Expedition *grown = realloc(journal->entries, sizeof(Expedition) * (size_t)next_capacity);
        if (grown == NULL) { return; }
        journal->entries = grown;
        journal->capacity = next_capacity;
    }
    journal->entries[journal->count] = *state;
    journal->count++;
}

int jrn_restore(Journal *journal, int steps, Expedition *target) {
    if (journal->count == 0) { return ST_EMPTY; }
    if (steps > journal->count) { return ST_STEPS; }
    for (int i = 0; i < steps; i++) {
        *target = journal->entries[journal->count - 1];
        journal->count--;
    }
    return ST_OK;
}
