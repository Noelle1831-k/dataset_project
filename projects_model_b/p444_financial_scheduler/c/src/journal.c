#include "common.h"

void jrn_init(Journal *journal)
{
    journal->records = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal)
{
    free(journal->records);
    journal->records = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, const Registry *snapshot,
                      const char *operation, const char *entry_id)
{
    if (journal->count >= journal->capacity) {
        int next = journal->capacity == 0 ? JRN_INITIAL_CAP : journal->capacity * 2;
        JournalRecord *grown =
            (JournalRecord *)realloc(journal->records,
                                     (size_t)next * sizeof(JournalRecord));
        if (grown == NULL) {
            return ST_RANGE;
        }
        journal->records = grown;
        journal->capacity = next;
    }
    journal->records[journal->count].state = *snapshot;
    snprintf(journal->records[journal->count].operation,
             sizeof(journal->records[journal->count].operation), "%s", operation);
    snprintf(journal->records[journal->count].entry_id,
             sizeof(journal->records[journal->count].entry_id), "%s", entry_id);
    journal->count += 1;
    return ST_OK;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

StatusCode jrn_target(Journal *journal, int64_t steps, Registry *out)
{
    int index;
    if (steps < 1 || steps > (int64_t)journal->count) {
        return ST_RANGE;
    }
    index = journal->count - (int)steps;
    *out = journal->records[index].state;
    journal->count = index;
    return ST_OK;
}
