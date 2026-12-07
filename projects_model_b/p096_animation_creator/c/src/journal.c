#include "common.h"

void jrn_init(Journal *journal)
{
    journal->count = 0;
    for (int i = 0; i < MAX_HISTORY; ++i) {
        journal->snapshots[i] = NULL;
    }
}

StatusCode jrn_record(Journal *journal, const Registry *registry)
{
    if (journal->count >= MAX_HISTORY) {
        free(journal->snapshots[0]);
        for (int i = 1; i < MAX_HISTORY; ++i) {
            journal->snapshots[i - 1] = journal->snapshots[i];
        }
        journal->snapshots[MAX_HISTORY - 1] = NULL;
        --journal->count;
    }
    Registry *copy = malloc(sizeof(Registry));
    if (copy == NULL) {
        return ST_INTERNAL;
    }
    memcpy(copy, registry, sizeof(Registry));
    journal->snapshots[journal->count] = copy;
    ++journal->count;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps)
{
    if (steps < 1 || steps > journal->count) {
        return ST_ROLLBACK;
    }
    int first = journal->count - (int)steps;
    memcpy(registry, journal->snapshots[first], sizeof(Registry));
    for (int i = first; i < journal->count; ++i) {
        free(journal->snapshots[i]);
        journal->snapshots[i] = NULL;
    }
    journal->count = first;
    return ST_OK;
}

void jrn_free(Journal *journal)
{
    for (int i = 0; i < journal->count; ++i) {
        free(journal->snapshots[i]);
        journal->snapshots[i] = NULL;
    }
    journal->count = 0;
}
