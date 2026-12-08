#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->depth = 0;
    journal->cap = 8;
    journal->items = (Snapshot *)malloc((size_t)journal->cap * sizeof(Snapshot));
    return journal->items == NULL ? ST_EMPTY : ST_OK;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->depth; ++index) {
        free(journal->items[index].items);
    }
    free(journal->items);
    journal->items = NULL;
    journal->depth = 0;
    journal->cap = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

static StatusCode journal_grow(Journal *journal) {
    if (journal->depth < journal->cap) {
        return ST_OK;
    }
    int capacity = journal->cap * 2;
    Snapshot *grown = (Snapshot *)realloc(
        journal->items, (size_t)capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return ST_EMPTY;
    }
    journal->items = grown;
    journal->cap = capacity;
    return ST_OK;
}

StatusCode jrn_record(Journal *journal, const Registry *reg) {
    if (journal->depth >= HISTORY_CAP) {
        free(journal->items[0].items);
        memmove(&journal->items[0], &journal->items[1],
                (size_t)(journal->depth - 1) * sizeof(Snapshot));
        --journal->depth;
    }
    StatusCode status = journal_grow(journal);
    if (status != ST_OK) {
        return status;
    }
    Snapshot *slot = &journal->items[journal->depth];
    slot->count = reg->count;
    slot->items = NULL;
    if (reg->count > 0) {
        slot->items = (Color *)malloc((size_t)reg->count * sizeof(Color));
        if (slot->items == NULL) {
            return ST_EMPTY;
        }
        reg_copy(reg, slot->items, &slot->count);
    }
    ++journal->depth;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int steps) {
    if (steps < 1) {
        return ST_RANGE;
    }
    if (steps > journal->depth) {
        return ST_JOURNAL_DEPTH;
    }
    for (int count = 0; count < steps; ++count) {
        Snapshot snapshot = journal->items[journal->depth - 1];
        --journal->depth;
        reg_restore(reg, snapshot.items, snapshot.count);
        free(snapshot.items);
    }
    return ST_OK;
}
