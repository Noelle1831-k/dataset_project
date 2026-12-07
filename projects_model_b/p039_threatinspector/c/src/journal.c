#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

StatusCode jrn_capture(Journal *journal, const Registry *reg) {
    if (journal->len >= journal->cap) {
        int next_cap = journal->cap == 0 ? 16 : journal->cap * 2;
        Snapshot *grown = (Snapshot *)realloc(
            journal->items, sizeof(Snapshot) * (size_t)next_cap);
        if (grown == NULL) return ST_CAPACITY;
        journal->items = grown;
        journal->cap = next_cap;
    }
    Snapshot snap;
    const StatusCode status = reg_snapshot(reg, &snap);
    if (status != ST_OK) return status;
    journal->items[journal->len] = snap;
    journal->len += 1;
    journal->mutations += 1;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->len;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps) {
    if (steps < 1 || steps > (int64_t)journal->len) return ST_RANGE;
    const int keep = journal->len - (int)steps;
    const Snapshot *target = &journal->items[keep];
    reg_restore(reg, target->records, target->count);
    for (int i = keep; i < journal->len; i += 1) {
        free(journal->items[i].records);
        journal->items[i].records = NULL;
    }
    journal->len = keep;
    journal->rollbacks += 1;
    journal->restored += steps;
    return ST_OK;
}

void jrn_destroy(Journal *journal) {
    for (int i = 0; i < journal->len; i += 1) free(journal->items[i].records);
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}
