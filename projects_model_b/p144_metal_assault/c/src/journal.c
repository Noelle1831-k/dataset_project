#include "common.h"

void jrn_clear(Journal *journal) {
    for (int i = 0; i < journal->size; ++i) {
        free(journal->items[i].rows);
    }
    free(journal->items);
    journal->items = NULL;
    journal->size = 0;
    journal->cap = 0;
}

bool jrn_record(Journal *journal, const Registry *reg) {
    if (journal->size >= MAX_JOURNAL) {
        return false;
    }
    if (journal->size == journal->cap) {
        int next = journal->cap == 0 ? 8 : journal->cap * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->items,
                                              (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->cap = next;
    }
    Snapshot snap;
    if (!reg_snapshot(reg, &snap)) {
        return false;
    }
    journal->items[journal->size] = snap;
    journal->size += 1;
    return true;
}

int jrn_remaining(const Journal *journal) {
    return journal->size;
}

int jrn_undo(Journal *journal, Registry *reg, int64_t steps) {
    int actual = steps < journal->size ? (int)steps : journal->size;
    for (int i = 0; i < actual; ++i) {
        Snapshot snap = journal->items[journal->size - 1];
        journal->size -= 1;
        reg_restore(reg, &snap);
        free(snap.rows);
    }
    return actual;
}

void jrn_free(Journal *journal) {
    jrn_clear(journal);
}
