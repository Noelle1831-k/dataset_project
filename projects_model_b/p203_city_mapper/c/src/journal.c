#include "common.h"

StatusCode jrn_init(Journal *journal, const Registry *initial) {
    memset(journal, 0, sizeof(*journal));
    journal->states = (Registry *)calloc(4, sizeof(Registry));
    if (journal->states == NULL) return ST_BAD_ARG;
    journal->state_cap = 4;
    journal->state_count = 1;
    reg_init(&journal->states[0]);
    return reg_copy(&journal->states[0], initial);
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->state_count; index++) reg_free(&journal->states[index]);
    free(journal->states);
    memset(journal, 0, sizeof(*journal));
}

static bool jrn_grow(Journal *journal) {
    size_t capacity = journal->state_cap * 2;
    Registry *grown = (Registry *)realloc(journal->states, capacity * sizeof(Registry));
    if (grown == NULL) return false;
    journal->states = grown;
    journal->state_cap = capacity;
    return true;
}

StatusCode jrn_record(Journal *journal, const Registry *state) {
    StatusCode status;
    if (journal->state_count == journal->state_cap && !jrn_grow(journal)) {
        return ST_BAD_ARG;
    }
    reg_init(&journal->states[journal->state_count]);
    status = reg_copy(&journal->states[journal->state_count], state);
    if (status != ST_OK) return status;
    journal->state_count++;
    if (journal->state_count > JOURNAL_MAX_DEPTH) {
        reg_free(&journal->states[0]);
        memmove(&journal->states[0], &journal->states[1],
                (journal->state_count - 1) * sizeof(Registry));
        journal->state_count--;
    }
    return ST_OK;
}

int64_t jrn_depth(const Journal *journal) {
    return (int64_t)journal->state_count - 1;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *current) {
    size_t count;
    size_t index;
    size_t step_count;
    StatusCode status;
    if (steps < 1 || steps > jrn_depth(journal)) return ST_EMPTY;
    count = (size_t)steps;
    index = journal->state_count - count - 1;
    status = reg_copy(current, &journal->states[index]);
    if (status != ST_OK) return status;
    for (step_count = index + 1; step_count < journal->state_count; step_count++) {
        reg_free(&journal->states[step_count]);
    }
    journal->state_count = index + 1;
    return ST_OK;
}
