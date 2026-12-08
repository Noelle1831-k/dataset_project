#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    jrn_clear(journal);
    free(journal->items);
    journal->items = NULL;
    journal->cap = 0;
}

void jrn_clear(Journal *journal) {
    for (int i = 0; i < journal->len; i++) snap_free(&journal->items[i]);
    journal->len = 0;
}

void jrn_record(Journal *journal, Snapshot snapshot) {
    if (journal->len == journal->cap) {
        int next = journal->cap == 0 ? 4 : journal->cap * 2;
        if (next > 64) next = 64;
        Snapshot *grown = (Snapshot *)realloc(journal->items, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            snap_free(&snapshot);
            return;
        }
        journal->items = grown;
        journal->cap = next;
    }
    if (journal->len >= 50) {
        snap_free(&journal->items[0]);
        memmove(journal->items, journal->items + 1, (size_t)(journal->len - 1) * sizeof(Snapshot));
        journal->len--;
    }
    journal->items[journal->len++] = snapshot;
}

bool jrn_rewind(Journal *journal, int64_t steps, Snapshot *target) {
    if (steps < 1 || steps > journal->len) return false;
    int index = journal->len - (int)steps;
    *target = journal->items[index];
    for (int i = index + 1; i < journal->len; i++) snap_free(&journal->items[i]);
    journal->len = index;
    return true;
}
