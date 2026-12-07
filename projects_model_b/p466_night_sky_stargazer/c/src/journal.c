#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_push(Journal *journal, const Registry *registry) {
    if (journal->count >= MAX_OBJECTS) {
        memmove(&journal->states[0], &journal->states[1],
                sizeof(Registry) * (size_t)(MAX_OBJECTS - 1));
        journal->count = MAX_OBJECTS - 1;
    }
    reg_snapshot(&journal->states[journal->count], registry);
    journal->count++;
}

StatusCode jrn_rollback(Journal *journal, int steps, Registry *restored) {
    int index;
    if (steps < 0 || steps > journal->count) return ST_ROLLBACK_RANGE;
    if (steps == 0) return ST_OK;
    index = journal->count - steps;
    reg_restore(restored, &journal->states[index]);
    journal->count = index;
    return ST_OK;
}
