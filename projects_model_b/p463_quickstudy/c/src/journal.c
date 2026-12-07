#include "common.h"

void jrn_init(JournalLog *log)
{
    log->depth = 0;
    log->pushes = 0;
    log->pops = 0;
}

bool jrn_push(JournalLog *log, const char *op, const Summary *snapshot)
{
    if (log->depth >= QS_JOURNAL_MAX) {
        return false;
    }
    JournalEntry *entry = &log->entries[log->depth];
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    dom_copy_summary(&entry->snapshot, snapshot);
    log->depth++;
    log->pushes++;
    return true;
}

bool jrn_pop(JournalLog *log, JournalEntry *out)
{
    if (log->depth <= 0) {
        return false;
    }
    log->depth--;
    *out = log->entries[log->depth];
    log->pops++;
    return true;
}

int jrn_depth(const JournalLog *log)
{
    return log->depth;
}
