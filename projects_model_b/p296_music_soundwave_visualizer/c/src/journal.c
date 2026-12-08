#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->len; ++index) {
        reg_free(&journal->items[index].state);
    }
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

static bool reserve_snapshots(Journal *journal, size_t needed) {
    if (needed <= journal->cap) return true;
    size_t capacity = journal->cap == 0 ? 8 : journal->cap * 2;
    while (capacity < needed) capacity *= 2;
    Snapshot *items = (Snapshot *)realloc(journal->items,
                                          capacity * sizeof(Snapshot));
    if (items == NULL) return false;
    journal->items = items;
    journal->cap = capacity;
    return true;
}

bool jrn_capture(Journal *journal, const Registry *reg) {
    if (!reserve_snapshots(journal, journal->len + 1)) return false;
    if (!reg_snapshot(reg, &journal->items[journal->len].state)) return false;
    ++journal->len;
    if (journal->len > 4096) {
        reg_free(&journal->items[0].state);
        memmove(&journal->items[0], &journal->items[1],
                (journal->len - 1) * sizeof(Snapshot));
        --journal->len;
    }
    return true;
}

int jrn_rollback(Journal *journal, Registry *reg, i64 steps) {
    if (steps <= 0 || (size_t)steps > journal->len) return -1;
    size_t start = journal->len - (size_t)steps;
    reg_restore(reg, &journal->items[start].state);
    for (size_t index = start; index < journal->len; ++index) {
        reg_free(&journal->items[index].state);
    }
    journal->len = start;
    return (int)journal->len;
}
