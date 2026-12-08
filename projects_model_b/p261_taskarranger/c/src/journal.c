#include "common.h"

void jrn_init(Journal *journal)
{
    journal->snaps = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_capture(Journal *journal, const Registry *reg)
{
    Task *copy = NULL;
    size_t count = 0;
    StatusCode status = reg_snapshot(reg, &copy, &count);
    if (status != ST_OK) {
        return status;
    }
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->snaps, next * sizeof(Snapshot));
        if (grown == NULL) {
            free(copy);
            return ST_FULL;
        }
        journal->snaps = grown;
        journal->capacity = next;
    }
    journal->snaps[journal->count].items = copy;
    journal->snaps[journal->count].count = count;
    journal->count += 1;
    return ST_OK;
}

uint64_t jrn_depth(const Journal *journal)
{
    return (uint64_t)journal->count;
}

bool jrn_can_rollback(const Journal *journal, int64_t steps)
{
    return steps >= 1 && steps <= 64 && (size_t)steps <= journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps, size_t *total)
{
    size_t index = 0;
    size_t i = 0;
    if (!jrn_can_rollback(journal, steps)) {
        return ST_NO_HISTORY;
    }
    index = journal->count - (size_t)steps;
    reg_restore(reg, journal->snaps[index].items, journal->snaps[index].count);
    *total = journal->snaps[index].count;
    for (i = index; i < journal->count; ++i) {
        free(journal->snaps[i].items);
    }
    journal->count = index;
    return ST_OK;
}

void jrn_free(Journal *journal)
{
    size_t i = 0;
    for (i = 0; i < journal->count; ++i) {
        free(journal->snaps[i].items);
    }
    free(journal->snaps);
    journal->snaps = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
