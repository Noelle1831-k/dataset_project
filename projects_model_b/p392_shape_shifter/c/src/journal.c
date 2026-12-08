#include "common.h"

void jrn_reset(Journal *journal) {
    journal->count = 0;
}

void jrn_capture(Journal *journal, const GameState *state) {
    if (journal->count >= MAX_HISTORY) {
        int i;
        for (i = 1; i < journal->count; ++i) {
            journal->frames[i - 1] = journal->frames[i];
        }
        --journal->count;
    }
    journal->frames[journal->count] = *state;
    ++journal->count;
}

StatusCode jrn_undo(Journal *journal, int steps, GameState *out) {
    int i;
    if (steps < 1 || steps > journal->count) return ST_HISTORY;
    for (i = 0; i < steps; ++i) {
        *out = journal->frames[journal->count - 1];
        --journal->count;
    }
    return ST_OK;
}
