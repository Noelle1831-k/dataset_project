#include "common.h"

bool jrn_has_capacity(const Journal *journal) {
    return journal->count < MAX_JOURNAL;
}

Snapshot jrn_capture(const Team *team) {
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    strncpy(snapshot.team, team->team, TEAM_NAME_CAP - 1);
    snapshot.score = team->score;
    snapshot.ticks = team->ticks;
    snapshot.updates = team->updates;
    return snapshot;
}

bool jrn_append(Journal *journal, const Snapshot *snapshot) {
    if (journal->count >= MAX_JOURNAL) {
        return false;
    }
    journal->entries[journal->count] = *snapshot;
    journal->count += 1;
    return true;
}

int jrn_history(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *count) {
    if (steps > (int64_t)journal->count) {
        *count = (int64_t)journal->count;
        return ST_EMPTY;
    }
    for (int64_t index = 0; index < steps; ++index) {
        Snapshot saved = journal->entries[journal->count - 1];
        journal->count -= 1;
        reg_restore(reg, &saved);
    }
    *count = steps;
    return ST_OK;
}
