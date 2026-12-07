#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static bool jrn_reserve(Journal *journal, size_t needed) {
    if (needed <= journal->capacity) {
        return true;
    }
    size_t next = journal->capacity == 0 ? 16 : journal->capacity * 2;
    while (next < needed) {
        next *= 2;
    }
    JournalEntry *grown = (JournalEntry *)realloc(journal->items, next * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->items = grown;
    journal->capacity = next;
    return true;
}

bool jrn_record(Journal *journal, const char *kind, const char *tid,
                bool had_before, const Task *before) {
    if (!jrn_reserve(journal, journal->count + 1)) {
        return false;
    }
    JournalEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->tid, sizeof(entry->tid), "%s", tid);
    entry->had_before = had_before;
    if (had_before && before != NULL) {
        entry->before = *before;
    }
    journal->count++;
    return true;
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t requested) {
    int64_t applied = 0;
    while (applied < requested && journal->count > 0) {
        JournalEntry *entry = &journal->items[journal->count - 1];
        if (entry->had_before) {
            reg_replace(registry, &entry->before);
        } else {
            reg_remove(registry, entry->tid);
        }
        journal->count--;
        applied++;
    }
    return applied;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
