#include "common.h"

void jrn_init(JournalLog *log)
{
    memset(log, 0, sizeof(*log));
}

void jrn_record(JournalLog *log, const char *kind, const char *id, int has_snapshot,
                const Snippet *snapshot)
{
    JournalEntry *entry;
    if (log->count >= JOURNAL_MAX) {
        memmove(&log->entries[0], &log->entries[1],
                (size_t)(JOURNAL_MAX - 1) * sizeof(JournalEntry));
        log->count = JOURNAL_MAX - 1;
    }
    entry = &log->entries[log->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof entry->kind, "%s", kind);
    snprintf(entry->id, sizeof entry->id, "%s", id);
    entry->has_snapshot = has_snapshot;
    if (has_snapshot && snapshot != NULL) {
        entry->snapshot = *snapshot;
    }
    log->count++;
}

int jrn_depth(const JournalLog *log)
{
    return log->count;
}

int jrn_empty(const JournalLog *log)
{
    return log->count == 0;
}

int jrn_pop(JournalLog *log, JournalEntry *out)
{
    if (log->count == 0) {
        return 0;
    }
    *out = log->entries[log->count - 1];
    log->count--;
    return 1;
}
