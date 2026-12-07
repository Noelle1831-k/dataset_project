#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    int index = 0;
    for (index = 0; index < journal->count; index += 1) {
        snap_free(&journal->items[index]);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

static StatusCode jrn_reserve(Journal *journal) {
    Snapshot *grown = NULL;
    int next_cap = journal->cap == 0 ? 8 : journal->cap * 2;
    if (journal->count < journal->cap) {
        return ST_OK;
    }
    grown = (Snapshot *)realloc(journal->items, sizeof(Snapshot) * (size_t)next_cap);
    if (grown == NULL) {
        return ST_DOMAIN;
    }
    journal->items = grown;
    journal->cap = next_cap;
    return ST_OK;
}

StatusCode jrn_record(Journal *journal, Snapshot *snapshot) {
    StatusCode status = jrn_reserve(journal);
    if (status != ST_OK) {
        return status;
    }
    journal->items[journal->count] = *snapshot;
    journal->count += 1;
    snapshot->records = NULL;
    snapshot->count = 0;
    return ST_OK;
}

bool jrn_restore(Journal *journal, int64_t steps, Snapshot *out) {
    int index = 0;
    int move = 0;
    if (steps < 1 || steps > (int64_t)journal->count) {
        return false;
    }
    index = journal->count - (int)steps;
    *out = journal->items[index];
    journal->items[index].records = NULL;
    journal->items[index].count = 0;
    for (move = index + 1; move < journal->count; move += 1) {
        snap_free(&journal->items[move]);
    }
    for (move = index + 1; move < journal->count; move += 1) {
        memset(&journal->items[move], 0, sizeof(Snapshot));
    }
    journal->count = index;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int64_t jrn_latest_version(const Journal *journal) {
    if (journal->count == 0) {
        return -1;
    }
    return journal->items[journal->count - 1].version;
}
