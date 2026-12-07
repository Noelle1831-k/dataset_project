#include "common.h"

void jrn_init(Journal *journal) {
    journal->states = NULL;
    journal->count = 0;
    journal->cap = 0;
}

static bool jrn_reserve(Journal *journal, size_t need) {
    if (need <= journal->cap) return true;
    size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
    while (next < need) next *= 2;
    State *states = (State *)realloc(journal->states, next * sizeof(State));
    if (states == NULL) return false;
    journal->states = states;
    journal->cap = next;
    return true;
}

StatusCode jrn_record(Journal *journal, State state) {
    if (!jrn_reserve(journal, journal->count + 1)) {
        state_free(&state);
        return ST_MEMORY;
    }
    journal->states[journal->count] = state;
    journal->count++;
    return ST_OK;
}

bool jrn_undo(Journal *journal, int64_t steps, State *out) {
    if (steps < 1 || (size_t)steps > journal->count) return false;
    size_t start = journal->count - (size_t)steps;
    *out = journal->states[start];
    for (size_t i = start + 1; i < journal->count; i++) state_free(&journal->states[i]);
    journal->count = start;
    return true;
}

size_t jrn_count(const Journal *journal) {
    return journal->count;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->count; i++) state_free(&journal->states[i]);
    free(journal->states);
    journal->states = NULL;
    journal->count = 0;
    journal->cap = 0;
}
