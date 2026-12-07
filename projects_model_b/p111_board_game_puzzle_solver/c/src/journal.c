#include "common.h"

void jrn_reset(Journal *journal) {
    journal->depth = 0;
    journal->event_count = 0;
}

void jrn_record(Journal *journal, const char *action, const char *piece_id,
                int tick) {
    (void)action;
    (void)piece_id;
    (void)tick;
    ++journal->event_count;
    if (journal->event_count > 2000) {
        journal->event_count = 2000;
    }
}

StatusCode jrn_push(Journal *journal, const Snapshot *snapshot) {
    if (journal->depth >= MAX_SNAPSHOTS) {
        return ST_CAPACITY;
    }
    journal->frames[journal->depth] = *snapshot;
    ++journal->depth;
    return ST_OK;
}

bool jrn_pop(Journal *journal, Snapshot *out) {
    if (journal->depth <= 0) {
        return false;
    }
    --journal->depth;
    *out = journal->frames[journal->depth];
    return true;
}

size_t jrn_depth(const Journal *journal) {
    return (size_t)journal->depth;
}
