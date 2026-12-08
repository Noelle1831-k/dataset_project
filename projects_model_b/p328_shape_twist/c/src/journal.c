#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_clear(Journal *journal) {
    journal->depth = 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

int jrn_record(Journal *journal, const State *state) {
    if (journal->depth == journal->capacity) {
        int next_capacity = journal->capacity == 0 ? 16 : journal->capacity * 2;
        State *grown = (State *)realloc(journal->entries,
            (size_t)next_capacity * sizeof(State));
        if (grown == NULL) {
            return 0;
        }
        journal->entries = grown;
        journal->capacity = next_capacity;
    }
    journal->entries[journal->depth] = *state;
    journal->depth++;
    return 1;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

int jrn_rollback(Journal *journal, int steps, State *chosen, int *applied) {
    if (journal->depth == 0) {
        return 0;
    }
    *applied = 0;
    while (*applied < steps && journal->depth > 0) {
        *chosen = journal->entries[journal->depth - 1];
        journal->depth--;
        (*applied)++;
    }
    return 1;
}
