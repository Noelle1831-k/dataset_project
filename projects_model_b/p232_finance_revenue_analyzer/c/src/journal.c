#include "common.h"

void jrn_init(Journal *journal)
{
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_remember(Journal *journal, const Registry *reg)
{
    Snapshot *grown;
    if (journal->count >= journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        if (next > 100000) {
            return 0;
        }
        grown = (Snapshot *)realloc(journal->items, sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return 0;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    reg_snapshot(reg, &journal->items[journal->count]);
    ++journal->count;
    return 1;
}

int jrn_rollback(Journal *journal, Registry *reg, int *remaining)
{
    if (journal->count <= 0) {
        return 0;
    }
    --journal->count;
    reg_restore(reg, &journal->items[journal->count]);
    *remaining = journal->count;
    return 1;
}

void jrn_free(Journal *journal)
{
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
