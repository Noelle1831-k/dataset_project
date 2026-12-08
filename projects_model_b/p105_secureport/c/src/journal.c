#include "common.h"

void jrn_init(Journal *journal) {
    journal->states = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; index++) free(journal->states[index].rows);
    free(journal->states);
    journal->states = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static bool jrn_reserve(Journal *journal, size_t wanted) {
    if (wanted <= journal->capacity) return true;
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    while (capacity < wanted) capacity *= 2;
    JState *states = realloc(journal->states, capacity * sizeof(JState));
    if (states == NULL) return false;
    journal->states = states;
    journal->capacity = capacity;
    return true;
}

bool jrn_record(Journal *journal, const char *action, const Registry *reg) {
    if (!jrn_reserve(journal, journal->count + 1)) return false;
    JState *state = &journal->states[journal->count];
    state->rows = NULL;
    state->count = 0;
    if (!reg_snapshot(reg, &state->rows, &state->count)) return false;
    snprintf(state->action, sizeof(state->action), "%s", action);
    journal->count++;
    return true;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *applied) {
    if (steps < 1 || (size_t)steps > journal->count) return false;
    for (int64_t index = 0; index < steps; index++) {
        JState state = journal->states[journal->count - 1];
        journal->count--;
        reg_restore(reg, state.rows, state.count);
        free(state.rows);
    }
    *applied = steps;
    return true;
}
