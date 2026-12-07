#include "common.h"

void jrn_init(Journal *journal, const Registry *registry) {
    journal->count = 1;
    reg_export(registry, &journal->snapshots[0]);
}

StatusCode jrn_capture(Journal *journal, const Registry *registry) {
    if (journal->count >= MAX_SNAPSHOTS) {
        memmove(&journal->snapshots[0], &journal->snapshots[1],
                sizeof(Registry) * (size_t)(MAX_SNAPSHOTS - 1));
        journal->count = MAX_SNAPSHOTS - 1;
    }
    reg_export(registry, &journal->snapshots[journal->count]);
    journal->count++;
    return ST_OK;
}

int jrn_history(const Journal *journal) {
    return journal->count - 1;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int available = jrn_history(journal);
    if (available == 0) {
        return ST_EMPTY;
    }
    if (steps < 1 || steps > available) {
        return ST_BAD_RANGE;
    }
    journal->count -= steps;
    reg_load(registry, &journal->snapshots[journal->count - 1]);
    return ST_OK;
}
