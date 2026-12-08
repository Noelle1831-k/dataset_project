#include "common.h"

void jrn_init(Journal *journal) {
    journal->len = 1;
    journal->version = 0;
    journal->states[0].nodes = NULL;
    journal->states[0].count = 0;
}

StatusCode jrn_commit(Journal *journal, const Registry *registry) {
    if (journal->version + 1 >= MAX_REVISIONS) {
        return ST_LIMIT;
    }
    Snapshot snapshot = reg_snapshot(registry);
    if (snapshot.count < 0) {
        return ST_LIMIT;
    }
    journal->version += 1;
    journal->states[journal->version] = snapshot;
    journal->len = (int)journal->version + 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, int64_t target, Registry *registry) {
    if (target < 0 || target > journal->version || target >= journal->len) {
        return ST_NO_REV;
    }
    Snapshot *selected = &journal->states[target];
    reg_restore(registry, selected);
    for (int index = (int)target + 1; index < journal->len; index += 1) {
        reg_dispose_snapshot(&journal->states[index]);
    }
    journal->len = (int)target + 1;
    journal->version = target;
    return ST_OK;
}

void jrn_dispose(Journal *journal) {
    free(journal->states[0].nodes);
    journal->states[0].nodes = NULL;
    for (int index = 1; index <= journal->version; index += 1) {
        reg_dispose_snapshot(&journal->states[index]);
    }
    journal->len = 0;
    journal->version = 0;
}
