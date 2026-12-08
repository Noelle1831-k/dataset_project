#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

StatusCode jrn_record(Journal *journal, const Transaction *transaction) {
    if (journal->count == journal->cap) {
        size_t next_cap = journal->cap == 0 ? 16 : journal->cap * 2;
        Transaction *next = (Transaction *)realloc(
            journal->items, next_cap * sizeof(Transaction));
        if (next == NULL) {
            return ST_STATE;
        }
        journal->items = next;
        journal->cap = next_cap;
    }
    journal->items[journal->count++] = *transaction;
    return ST_OK;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_pop(Journal *journal, Transaction *out) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    journal->count--;
    *out = journal->items[journal->count];
    return ST_OK;
}
