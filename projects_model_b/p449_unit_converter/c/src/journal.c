#include "common.h"

void jrn_init(Journal *journal)
{
    journal->count = 0;
    journal->seq = 0;
}

void jrn_capture(Journal *journal, const Registry *registry,
                 const char *operation)
{
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->items[0], &journal->items[1],
                (MAX_JOURNAL - 1) * sizeof(JournalEntry));
        --journal->count;
    }
    JournalEntry *entry = &journal->items[journal->count];
    entry->seq = ++journal->seq;
    snprintf(entry->operation, sizeof(entry->operation), "%s", operation);
    reg_snapshot(registry, &entry->snapshot);
    ++journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int64_t *restored, int64_t *sequence, int64_t *records)
{
    if (steps < 1 || (size_t)steps > journal->count) {
        return ST_NO_HISTORY;
    }
    size_t index = journal->count - (size_t)steps;
    reg_restore(registry, &journal->items[index].snapshot);
    journal->count = index;
    *restored = steps;
    *sequence = journal->seq;
    *records = (int64_t)reg_count(registry);
    return ST_OK;
}
