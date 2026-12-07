#include "common.h"

StatusCode jrn_init(JournalLog *journal)
{
    journal->entries = calloc((size_t)MAX_JOURNAL, sizeof(JournalEntry));
    if (journal->entries == NULL) {
        journal->count = 0;
        journal->capacity = 0;
        return ST_FULL;
    }
    journal->count = 0;
    journal->capacity = MAX_JOURNAL;
    return ST_OK;
}

void jrn_destroy(JournalLog *journal)
{
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(JournalLog *journal, const char *operation,
                      const char *ident, const Registry *state)
{
    if (journal->count >= journal->capacity) {
        return ST_FULL;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->operation, sizeof(entry->operation), "%s", operation);
    snprintf(entry->ident, sizeof(entry->ident), "%s", ident);
    memcpy(&entry->state, state, sizeof(Registry));
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_revert(JournalLog *journal, int steps,
                      Registry *target, StatusCode *error)
{
    if (steps < 1) {
        *error = ST_BAD_ARG;
        return *error;
    }
    if (steps > journal->count) {
        *error = ST_UNDERFLOW;
        return *error;
    }
    int keep = journal->count - steps;
    memcpy(target, &journal->entries[keep].state, sizeof(Registry));
    journal->count = keep;
    *error = ST_OK;
    return ST_OK;
}
