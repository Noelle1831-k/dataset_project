#include "common.h"

bool jrn_init(Journal *journal, int limit) {
    journal->snaps = NULL;
    journal->depth = 0;
    journal->limit = limit;
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->snaps);
    journal->snaps = NULL;
    journal->depth = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

static bool reserve(Journal *journal) {
    if (journal->snaps != NULL) {
        return true;
    }
    State *memory = malloc(sizeof(State) * (size_t)journal->limit);
    if (memory == NULL) {
        return false;
    }
    journal->snaps = memory;
    return true;
}

bool jrn_capture(Journal *journal, const State *state) {
    if (!reserve(journal)) {
        return false;
    }
    if (journal->depth >= journal->limit) {
        memmove(journal->snaps, journal->snaps + 1,
                sizeof(State) * (size_t)(journal->limit - 1));
        journal->depth = journal->limit - 1;
    }
    journal->snaps[journal->depth++] = *state;
    return true;
}

bool jrn_can_restore(const Journal *journal, int64_t steps) {
    return steps > 0 && steps <= journal->depth;
}

bool jrn_restore(Journal *journal, int64_t steps, State *out) {
    if (!jrn_can_restore(journal, steps)) {
        return false;
    }
    for (int64_t i = 0; i < steps; i++) {
        *out = journal->snaps[journal->depth - 1];
        journal->depth--;
    }
    return true;
}
