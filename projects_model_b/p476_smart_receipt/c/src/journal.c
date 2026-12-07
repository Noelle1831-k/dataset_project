#include "common.h"

StatusCode jrn_init(Journal *journal, int capacity) {
    journal->snapshots = NULL;
    journal->depth = 0;
    journal->capacity = 0;
    if (capacity <= 0) {
        return ST_BAD_ARG;
    }
    journal->snapshots = (Registry *)calloc((size_t)capacity, sizeof(Registry));
    if (journal->snapshots == NULL) {
        return ST_EMPTY;
    }
    journal->capacity = capacity;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, const Registry *registry) {
    if (journal->depth >= journal->capacity) {
        return ST_EMPTY;
    }
    reg_snapshot(registry, &journal->snapshots[journal->depth]);
    journal->depth++;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int restore_at;
    if (steps == 0) {
        return ST_OK;
    }
    if (steps < 0 || steps > journal->depth) {
        return ST_EMPTY;
    }
    restore_at = journal->depth - steps;
    reg_snapshot(&journal->snapshots[restore_at], registry);
    journal->depth = restore_at;
    return ST_OK;
}
