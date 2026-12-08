#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, Snapshot snapshot) {
    if (journal->count >= journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->items, sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return ST_BAD_ARG;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    journal->items[journal->count] = snapshot;
    journal->count += 1;
    return ST_OK;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out) {
    int index;
    int discard;
    if (steps < 1 || steps > (int64_t)journal->count) {
        return ST_RANGE;
    }
    index = journal->count - (int)steps;
    *out = journal->items[index];
    journal->items[index].records = NULL;
    for (discard = index + 1; discard < journal->count; ++discard) {
        reg_snapshot_free(&journal->items[discard]);
    }
    journal->count = index;
    return ST_OK;
}

void jrn_dispose(Journal *journal) {
    int index;
    for (index = 0; index < journal->count; ++index) {
        reg_snapshot_free(&journal->items[index]);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
