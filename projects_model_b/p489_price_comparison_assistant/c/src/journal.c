#include "common.h"

static bool jrn_reserve(Journal *journal)
{
    if (journal->len < journal->cap) {
        return true;
    }
    size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
    Snapshot *grown = (Snapshot *)realloc(journal->items, next * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    journal->items = grown;
    journal->cap = next;
    return true;
}

void jrn_init(Journal *journal)
{
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal)
{
    for (size_t i = 0; i < journal->len; i++) {
        free(journal->items[i].items);
    }
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

bool jrn_capture(Journal *journal, const Registry *reg)
{
    if (!jrn_reserve(journal)) {
        return false;
    }
    Snapshot snapshot = reg_snapshot(reg);
    if (snapshot.len > 0 && snapshot.items == NULL) {
        return false;
    }
    journal->items[journal->len] = snapshot;
    journal->len++;
    return true;
}

size_t jrn_count(const Journal *journal)
{
    return journal->len;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
                        size_t *remaining)
{
    if (steps < 1 || steps > (int64_t)journal->len) {
        return ST_HISTORY;
    }
    size_t index = journal->len - (size_t)steps;
    const Snapshot *target = &journal->items[index];
    reg_restore(reg, target);
    for (size_t i = index; i < journal->len; i++) {
        free(journal->items[i].items);
        journal->items[i].items = NULL;
        journal->items[i].len = 0;
    }
    journal->len = index;
    *remaining = reg_size(reg);
    return ST_OK;
}
