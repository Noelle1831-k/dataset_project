#include "common.h"

void jrn_init(Journal *journal) {
    journal->len = 0;
    journal->start = 0;
}

void jrn_capture(Journal *journal, const Registry *registry) {
    int slot;
    if (journal->len < MAX_SNAPSHOTS) {
        slot = (journal->start + journal->len) % MAX_SNAPSHOTS;
        journal->len += 1;
    } else {
        slot = journal->start;
        journal->start = (journal->start + 1) % MAX_SNAPSHOTS;
    }
    reg_snapshot(registry, &journal->slots[slot]);
}

i64 jrn_rollback(Journal *journal, Registry *registry, i64 steps, StatusCode *status) {
    int slot;
    if (journal->len == 0) {
        *status = ST_EMPTY;
        return 0;
    }
    if (steps > (i64)journal->len) {
        *status = ST_HISTORY;
        return 0;
    }
    slot = (journal->start + journal->len - (int)steps) % MAX_SNAPSHOTS;
    reg_restore(registry, &journal->slots[slot]);
    journal->len -= (int)steps;
    *status = ST_OK;
    return steps;
}
