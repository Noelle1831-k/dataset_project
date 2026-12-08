#include "common.h"

void journal_init(Journal *journal) {
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
    journal->depth = 0;
}

void journal_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
    journal->depth = 0;
}

bool journal_push(Journal *journal, const Registry *reg) {
    Snapshot *grown;
    if (journal->len >= journal->cap) {
        int new_cap = journal->cap > 0 ? journal->cap * 2 : 8;
        grown = (Snapshot *)realloc(journal->items,
                                    (size_t)new_cap * sizeof(Snapshot));
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->cap = new_cap;
    }
    journal->items[journal->len] = *reg;
    ++journal->len;
    journal->depth = journal->len;
    return true;
}

bool journal_undo(Journal *journal, Registry *reg, int64_t steps) {
    int64_t i;
    if (steps < 1 || steps > (int64_t)journal->len) {
        return false;
    }
    for (i = 0; i < steps; ++i) {
        --journal->len;
        *reg = journal->items[journal->len];
        journal->depth = journal->len;
    }
    return true;
}
