#include "common.h"

void jrn_init(Journal *journal) {
    journal->states = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->depth >= GM_MAX_DEPTH) {
        memmove(journal->states, journal->states + 1,
                (size_t)(journal->depth - 1) * sizeof(Registry));
        journal->depth -= 1;
    }
    if (journal->depth == journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        if (next > GM_MAX_DEPTH) {
            next = GM_MAX_DEPTH;
        }
        Registry *grown = realloc(journal->states, (size_t)next * sizeof(Registry));
        if (grown == NULL) {
            return;
        }
        journal->states = grown;
        journal->capacity = next;
    }
    journal->states[journal->depth] = *registry;
    journal->depth += 1;
}

i64 jrn_rollback(Journal *journal, Registry *registry, i64 steps) {
    i64 applied = 0;
    while (applied < steps && journal->depth > 0) {
        journal->depth -= 1;
        *registry = journal->states[journal->depth];
        applied += 1;
    }
    return applied;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

void jrn_free(Journal *journal) {
    free(journal->states);
    journal->states = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}
