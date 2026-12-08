#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_checkpoint(Journal *journal, const Registry *registry) {
    if (journal->count >= MAX_HISTORY) {
        memmove(&journal->states[0], &journal->states[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Registry));
        --journal->count;
    }
    journal->states[journal->count] = *registry;
    ++journal->count;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (journal->count == 0) return 0;
    int undone = 0;
    while (undone < steps && journal->count > 0) {
        --journal->count;
        *registry = journal->states[journal->count];
        ++undone;
    }
    return undone;
}
