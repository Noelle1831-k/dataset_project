#include "common.h"

void jrn_clear(Journal *journal) {
    journal->head = 0;
    journal->count = 0;
}

void jrn_capture(Journal *journal, const CoreState *state) {
    if (journal->count == JRN_MAX) {
        journal->states[journal->head] = *state;
        journal->head = (journal->head + 1) % JRN_MAX;
        return;
    }
    int slot = (journal->head + journal->count) % JRN_MAX;
    journal->states[slot] = *state;
    ++journal->count;
}

bool jrn_rollback(Journal *journal, int steps, CoreState *out) {
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    int index = (journal->head + journal->count - steps) % JRN_MAX;
    *out = journal->states[index];
    journal->count -= steps;
    return true;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}
