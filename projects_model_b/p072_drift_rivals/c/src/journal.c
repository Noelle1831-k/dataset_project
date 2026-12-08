#include "common.h"

static bool jrn_reserve(Journal *journal, size_t needed) {
    JournalEntry *grown;
    size_t capacity;
    if (needed <= journal->cap) {
        return true;
    }
    capacity = journal->cap == 0 ? 8 : journal->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (JournalEntry *)realloc(journal->items, capacity * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->items = grown;
    journal->cap = capacity;
    return true;
}

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    size_t i;
    for (i = 0; i < journal->count; ++i) {
        reg_free(&journal->items[i].before);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
}

StatusCode jrn_record(Journal *journal, const Registry *before, const char *action) {
    JournalEntry *entry;
    if (!jrn_reserve(journal, journal->count + 1)) {
        return ST_BAD_ARG;
    }
    entry = &journal->items[journal->count];
    if (reg_clone(before, &entry->before) != ST_OK) {
        return ST_BAD_ARG;
    }
    strncpy(entry->action, action, sizeof(entry->action) - 1);
    entry->action[sizeof(entry->action) - 1] = '\0';
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_rewind(Journal *journal, int64_t steps, Registry *registry) {
    size_t count;
    size_t start;
    size_t i;
    if (steps < 1 || (size_t)steps > journal->count) {
        return ST_EMPTY;
    }
    count = (size_t)steps;
    start = journal->count - count;
    reg_replace(registry, &journal->items[start].before);
    for (i = start; i < journal->count; ++i) {
        reg_free(&journal->items[i].before);
    }
    journal->count = start;
    return ST_OK;
}
