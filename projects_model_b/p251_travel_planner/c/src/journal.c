#include "common.h"

void jrn_init(Journal *journal) {
    journal->slots = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->len; index++) {
        free(journal->slots[index].rows);
    }
    free(journal->slots);
    journal->slots = NULL;
    journal->len = 0;
    journal->cap = 0;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len;
}

static bool journal_grow(Journal *journal) {
    size_t cap = journal->cap == 0 ? 8 : journal->cap * 2;
    Snapshot *slots;
    if (journal->len < journal->cap) {
        return true;
    }
    slots = (Snapshot *)realloc(journal->slots, cap * sizeof(Snapshot));
    if (slots == NULL) {
        return false;
    }
    journal->slots = slots;
    journal->cap = cap;
    return true;
}

StatusCode jrn_push(Journal *journal, const Registry *reg) {
    Route *rows = NULL;
    int count = 0;
    StatusCode st = reg_snapshot(reg, &rows, &count);
    if (st != ST_OK) {
        return st;
    }
    if (!journal_grow(journal)) {
        free(rows);
        return ST_EMPTY;
    }
    journal->slots[journal->len].rows = rows;
    journal->slots[journal->len].count = count;
    journal->len++;
    if (journal->len > HISTORY_CAP) {
        free(journal->slots[0].rows);
        memmove(&journal->slots[0], &journal->slots[1],
                (journal->len - 1) * sizeof(Snapshot));
        journal->len--;
    }
    return ST_OK;
}

StatusCode jrn_restore(Journal *journal, Registry *reg, size_t steps, size_t *undone) {
    size_t count;
    size_t target;
    size_t index;
    StatusCode st;
    if (journal->len == 0) {
        return ST_EMPTY;
    }
    count = steps;
    if (count > journal->len) {
        count = journal->len;
    }
    target = journal->len - count;
    st = reg_load(reg, journal->slots[target].rows, journal->slots[target].count);
    if (st != ST_OK) {
        return st;
    }
    for (index = target; index < journal->len; index++) {
        free(journal->slots[index].rows);
        journal->slots[index].rows = NULL;
    }
    journal->len = target;
    *undone = count;
    return ST_OK;
}
