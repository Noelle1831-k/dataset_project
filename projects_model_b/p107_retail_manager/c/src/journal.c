#include "common.h"

StatusCode jrn_reset(Journal *journal, const StoreState *state) {
    free(journal->slots);
    journal->slots = NULL;
    journal->count = 0;
    journal->capacity = 4;
    journal->cursor = -1;
    journal->slots = (StoreState *)malloc(sizeof(StoreState) * (size_t)journal->capacity);
    if (journal->slots == NULL) {
        journal->capacity = 0;
        return ST_INTERNAL;
    }
    journal->slots[0] = *state;
    journal->count = 1;
    journal->cursor = 0;
    return ST_OK;
}

StatusCode jrn_commit(Journal *journal, const StoreState *state) {
    if (journal->slots == NULL || journal->cursor < 0) {
        return ST_STATE;
    }
    int keep = journal->cursor + 1;
    if (keep < journal->count) {
        journal->count = keep;
    }
    if (journal->count >= journal->capacity) {
        int next = journal->capacity * 2;
        StoreState *grown = (StoreState *)realloc(journal->slots, sizeof(StoreState) * (size_t)next);
        if (grown == NULL) {
            return ST_INTERNAL;
        }
        journal->slots = grown;
        journal->capacity = next;
    }
    journal->slots[journal->count] = *state;
    journal->count += 1;
    journal->cursor = journal->count - 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, StoreState *restored) {
    if (journal->cursor <= 0) {
        return ST_EMPTY;
    }
    if (steps > journal->cursor) {
        return ST_RANGE;
    }
    journal->cursor -= (int)steps;
    *restored = journal->slots[journal->cursor];
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->slots);
    journal->slots = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->cursor = -1;
}
