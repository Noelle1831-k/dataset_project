#include "common.h"

void jrn_init(Journal *journal, int limit) {
    journal->start = 0;
    journal->count = 0;
    journal->limit = limit > 0 ? limit : 1;
    journal->snaps = (Snapshot *)malloc(sizeof(Snapshot) * (size_t)journal->limit);
}

void jrn_free(Journal *journal) {
    free(journal->snaps);
    journal->snaps = NULL;
    journal->count = 0;
}

void jrn_capture(Journal *journal, const Registry *registry, int64_t turns) {
    if (journal->snaps == NULL) return;
    if (journal->count >= journal->limit) {
        journal->start = (journal->start + 1) % journal->limit;
        journal->count -= 1;
    }
    int index = (journal->start + journal->count) % journal->limit;
    reg_snapshot(registry, &journal->snaps[index]);
    journal->snaps[index].turns = turns;
    journal->count += 1;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int64_t *turns) {
    if (steps < 1 || steps > (int64_t)journal->count) return ST_ROLLBACK_RANGE;
    for (int64_t i = 0; i < steps; ++i) {
        int index = (journal->start + journal->count - 1) % journal->limit;
        reg_restore(registry, &journal->snaps[index]);
        *turns = journal->snaps[index].turns;
        journal->count -= 1;
    }
    return ST_OK;
}
