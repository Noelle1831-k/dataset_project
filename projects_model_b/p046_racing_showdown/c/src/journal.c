#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    journal->limit = MAX_HISTORY;
}

void jrn_push(Journal *journal, const RaceState *state) {
    if (journal->count >= journal->limit) {
        memmove(&journal->states[0], &journal->states[1],
                (size_t)(journal->count - 1) * sizeof(RaceState));
        journal->count -= 1;
    }
    journal->states[journal->count] = *state;
    journal->count += 1;
}

StatusCode jrn_undo(Journal *journal, int steps, RaceState *out) {
    int i;
    if (steps < 1 || steps > journal->limit || journal->count < steps) {
        return ST_NO_HISTORY;
    }
    for (i = 0; i < steps; ++i) {
        journal->count -= 1;
        *out = journal->states[journal->count];
    }
    return ST_OK;
}

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

void jrn_pop(Journal *journal) {
    if (journal->count > 0) {
        journal->count -= 1;
    }
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
