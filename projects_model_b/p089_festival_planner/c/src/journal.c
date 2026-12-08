#include "common.h"

StatusCode jrn_init(Journal *journal)
{
    journal->snapshots = calloc(MAX_SNAPSHOTS, sizeof(Registry));
    journal->entries = calloc(MAX_ENTRIES, sizeof(LogEntry));
    journal->depth = 0;
    journal->log_count = 0;
    if (journal->snapshots == NULL || journal->entries == NULL) {
        free(journal->snapshots);
        free(journal->entries);
        journal->snapshots = NULL;
        journal->entries = NULL;
        return ST_INTERNAL;
    }
    return ST_OK;
}

void jrn_free(Journal *journal)
{
    free(journal->snapshots);
    free(journal->entries);
    journal->snapshots = NULL;
    journal->entries = NULL;
}

void jrn_reset(Journal *journal)
{
    journal->depth = 0;
    journal->log_count = 0;
}

StatusCode jrn_capture(Journal *journal, const Registry *reg)
{
    if (journal->depth >= MAX_SNAPSHOTS) {
        return ST_LIMIT;
    }
    journal->snapshots[journal->depth] = *reg;
    journal->depth += 1;
    return ST_OK;
}

void jrn_record(Journal *journal, const char *action, const char *detail)
{
    LogEntry *entry;
    if (journal->log_count >= MAX_ENTRIES) {
        memmove(&journal->entries[0], &journal->entries[1],
                (MAX_ENTRIES - 1) * sizeof(LogEntry));
        journal->log_count = MAX_ENTRIES - 1;
    }
    entry = &journal->entries[journal->log_count];
    entry->seq = journal->log_count == 0 ? 1 : journal->entries[journal->log_count - 1].seq + 1;
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    snprintf(entry->detail, sizeof(entry->detail), "%s", detail);
    journal->log_count += 1;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps)
{
    int index;
    if (steps < 1 || steps > journal->depth) {
        return ST_ROLLBACK;
    }
    index = journal->depth - (int) steps;
    *reg = journal->snapshots[index];
    journal->depth = index;
    return ST_OK;
}

void jrn_print_entries(const Journal *journal, int64_t limit)
{
    int count;
    int start;
    int i;
    printf("JOURNAL entries=%d\n", journal->log_count);
    count = (int) (limit < journal->log_count ? limit : journal->log_count);
    start = journal->log_count - count;
    for (i = start; i < journal->log_count; ++i) {
        printf("LOG seq=%" PRId64 " action=%s detail=%s\n",
               journal->entries[i].seq, journal->entries[i].action, journal->entries[i].detail);
    }
}
