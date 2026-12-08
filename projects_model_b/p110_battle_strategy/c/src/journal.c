#include "common.h"

void jrn_clear(Journal *journal) {
    journal->start = 0;
    journal->count = 0;
}

void jrn_record(Journal *journal, const Board *board) {
    if (journal->count >= JOURNAL_CAPACITY) {
        journal->start = (journal->start + 1) % JOURNAL_CAPACITY;
        journal->count--;
    }
    int slot = (journal->start + journal->count) % JOURNAL_CAPACITY;
    journal->slots[slot] = *board;
    journal->count++;
}

StatusCode jrn_pop(Journal *journal, Board *out) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    int slot = (journal->start + journal->count - 1) % JOURNAL_CAPACITY;
    *out = journal->slots[slot];
    journal->count--;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
