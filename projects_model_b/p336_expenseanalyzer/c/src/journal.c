#include "common.h"

static bool jrn_reserve(Journal *journal, size_t needed) {
    Snapshot *grown;
    size_t capacity;
    if (journal->capacity >= needed) {
        return true;
    }
    capacity = journal->capacity == 0 ? 16 : journal->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Snapshot *)realloc(journal->rows, capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    journal->rows = grown;
    journal->capacity = capacity;
    return true;
}

void jrn_init(Journal *journal) {
    journal->rows = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->count; index++) {
        free(journal->rows[index].items);
    }
    free(journal->rows);
    journal->rows = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_remember(Journal *journal, const Registry *reg, int64_t budget) {
    Expense *copy;
    size_t count = 0;
    if (!jrn_reserve(journal, journal->count + 1)) {
        return false;
    }
    copy = reg_snapshot(reg, &count);
    if (count > 0 && copy == NULL) {
        return false;
    }
    journal->rows[journal->count].items = copy;
    journal->rows[journal->count].count = count;
    journal->rows[journal->count].budget = budget;
    journal->count++;
    return true;
}

bool jrn_rollback(Journal *journal, int steps, Expense **items,
                  size_t *count, int64_t *budget) {
    size_t index;
    size_t cursor;
    if (steps < 1 || (size_t)steps > journal->count) {
        return false;
    }
    index = journal->count - (size_t)steps;
    *items = journal->rows[index].items;
    *count = journal->rows[index].count;
    *budget = journal->rows[index].budget;
    journal->rows[index].items = NULL;
    for (cursor = index; cursor < journal->count; cursor++) {
        free(journal->rows[cursor].items);
    }
    journal->count = index;
    return true;
}
