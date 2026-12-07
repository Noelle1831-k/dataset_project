#include "common.h"

void jrn_reset(JournalLog *log, const State *state)
{
    memset(log, 0, sizeof(*log));
    log->snapshots[0] = *state;
    log->snapshot_count = 1;
    log->entry_count = 0;
    log->seq = 0;
}

void jrn_record(JournalLog *log, const State *state, const char *command,
                const char *note)
{
    JournalEntry *entry;
    if (log->snapshot_count >= MAX_SNAPSHOTS) {
        memmove(&log->snapshots[0], &log->snapshots[1],
                sizeof(State) * (size_t)(MAX_SNAPSHOTS - 1));
        memmove(&log->entries[0], &log->entries[1],
                sizeof(JournalEntry) * (size_t)(MAX_SNAPSHOTS - 1));
        log->snapshot_count -= 1;
        log->entry_count -= 1;
    }
    log->seq += 1;
    entry = &log->entries[log->entry_count];
    memset(entry, 0, sizeof(*entry));
    entry->seq = log->seq;
    entry->tick = state->tick;
    strcpy(entry->command, command);
    strncpy(entry->note, note, sizeof(entry->note) - 1);
    entry->note[sizeof(entry->note) - 1] = '\0';
    log->entry_count += 1;
    log->snapshots[log->snapshot_count] = *state;
    log->snapshot_count += 1;
}

int jrn_depth(const JournalLog *log)
{
    return log->snapshot_count > 0 ? log->snapshot_count - 1 : 0;
}

int jrn_size(const JournalLog *log)
{
    return log->entry_count;
}

bool jrn_rollback(JournalLog *log, int steps, State *restored, char *error)
{
    int keep;
    if (steps < 1 || steps > jrn_depth(log)) {
        strcpy(error, "ROLLBACK_RANGE");
        return false;
    }
    keep = log->snapshot_count - 1 - steps;
    *restored = log->snapshots[keep];
    log->snapshot_count = keep + 1;
    log->entry_count = keep;
    log->seq = log->entry_count;
    error[0] = '\0';
    return true;
}

int jrn_history(const JournalLog *log, int limit, JournalEntry *rows)
{
    int start = 0;
    int count;
    if (limit > 0 && limit < log->entry_count) {
        start = log->entry_count - limit;
    }
    count = log->entry_count - start;
    if (count > 0) {
        memcpy(rows, &log->entries[start], sizeof(JournalEntry) * (size_t)count);
    }
    return count;
}
