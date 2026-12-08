#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

StatusCode jrn_capture(Journal *journal, const Registry *reg)
{
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->snaps, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) return ST_BAD_ARG;
        journal->snaps = grown;
        journal->capacity = next;
    }
    Pattern *copy = NULL;
    if (reg->count > 0) {
        copy = (Pattern *)malloc((size_t)reg->count * sizeof(Pattern));
        if (copy == NULL) return ST_BAD_ARG;
        memcpy(copy, reg->items, (size_t)reg->count * sizeof(Pattern));
    }
    journal->snaps[journal->count].items = copy;
    journal->snaps[journal->count].count = reg->count;
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps)
{
    if (steps < 1 || steps > journal->count) return ST_ROLLBACK;
    for (int64_t n = 0; n < steps; n += 1) {
        Snapshot *snapshot = &journal->snaps[journal->count - 1];
        reg_init(reg);
        if (snapshot->count > 0) memcpy(reg->items, snapshot->items, (size_t)snapshot->count * sizeof(Pattern));
        reg->count = snapshot->count;
        free(snapshot->items);
        snapshot->items = NULL;
        journal->count -= 1;
    }
    return ST_OK;
}

int64_t jrn_remaining(const Journal *journal)
{
    return (int64_t)journal->count;
}

void jrn_free(Journal *journal)
{
    for (int i = 0; i < journal->count; i += 1) free(journal->snaps[i].items);
    free(journal->snaps);
    jrn_init(journal);
}
