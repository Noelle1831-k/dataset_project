#include "common.h"

void jrn_init(Journal *journal) {
    journal->states = NULL;
    journal->len = 0;
    journal->cap = 0;
    journal->events = 0;
}

void jrn_reset(Journal *journal, const StoreState *state) {
    if (journal->states == NULL) {
        journal->cap = 8;
        journal->states = malloc(sizeof(StoreState) * (size_t)journal->cap);
    }
    journal->len = 0;
    journal->events = 0;
    if (journal->states == NULL) {
        journal->cap = 0;
        return;
    }
    journal->states[0] = *state;
    journal->len = 1;
    journal->events = 1;
}

StatusCode jrn_record(Journal *journal, const StoreState *state) {
    if (journal->len >= journal->cap) {
        int next_cap = journal->cap == 0 ? 8 : journal->cap * 2;
        StoreState *next =
            realloc(journal->states, sizeof(StoreState) * (size_t)next_cap);
        if (next == NULL) {
            return ST_BAD_ARG;
        }
        journal->states = next;
        journal->cap = next_cap;
    }
    journal->states[journal->len] = *state;
    journal->len += 1;
    journal->events += 1;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->len == 0 ? 0 : journal->len - 1;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, StoreState *restored) {
    if (journal->len == 0 || steps > jrn_depth(journal)) {
        return ST_HISTORY;
    }
    int index = journal->len - (int)steps - 1;
    *restored = journal->states[index];
    journal->len = index + 1;
    journal->events = journal->len;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->states);
    journal->states = NULL;
    journal->len = 0;
    journal->cap = 0;
    journal->events = 0;
}
