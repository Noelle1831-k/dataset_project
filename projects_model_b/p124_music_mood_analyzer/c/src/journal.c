#include "common.h"

void jrn_init(JournalLog *log)
{
    memset(log, 0, sizeof(JournalLog));
}

void jrn_push(JournalLog *log, JournalKind kind, const Track *snapshot)
{
    if (log->count >= JOURNAL_CAPACITY) {
        memmove(&log->entries[0], &log->entries[1],
                sizeof(JournalEntry) * (size_t)(JOURNAL_CAPACITY - 1));
        log->count = JOURNAL_CAPACITY - 1;
        log->dropped += 1;
    }
    JournalEntry *entry = &log->entries[log->count];
    entry->kind = kind;
    snprintf(entry->id, sizeof(entry->id), "%s", snapshot->id);
    entry->snapshot = *snapshot;
    log->count += 1;
}

bool jrn_pop(JournalLog *log, JournalEntry *out)
{
    if (log->count == 0) {
        return false;
    }
    log->count -= 1;
    *out = log->entries[log->count];
    return true;
}

bool jrn_empty(const JournalLog *log)
{
    return log->count == 0;
}

int jrn_size(const JournalLog *log)
{
    return log->count;
}

int jrn_dropped(const JournalLog *log)
{
    return log->dropped;
}
