#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->limit = 10000;
}

void jrn_free(JournalLog *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static bool jrn_reserve(JournalLog *journal, size_t needed) {
    if (needed <= journal->capacity) return true;
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    while (capacity < needed) capacity *= 2;
    JournalEntry *entries = (JournalEntry *)realloc(
        journal->entries, capacity * sizeof(JournalEntry));
    if (entries == NULL) return false;
    journal->entries = entries;
    journal->capacity = capacity;
    return true;
}

bool jrn_record(JournalLog *journal, const char *kind, const Record *before,
                const Record *after, bool has_before, bool has_after) {
    if (journal->count == journal->limit) {
        memmove(&journal->entries[0], &journal->entries[1],
                (journal->count - 1) * sizeof(JournalEntry));
        journal->count -= 1;
    }
    if (!jrn_reserve(journal, journal->count + 1)) return false;
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    entry->has_before = has_before;
    entry->has_after = has_after;
    if (has_before) entry->before = *before;
    if (has_after) entry->after = *after;
    journal->count += 1;
    return true;
}

StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int steps,
                        int *applied) {
    *applied = 0;
    if (journal->count == 0) return ST_EMPTY;
    if (steps < 1 || (size_t)steps > journal->count) return ST_RANGE;
    for (int step = 0; step < steps; ++step) {
        JournalEntry entry = journal->entries[journal->count - 1];
        journal->count -= 1;
        if (strcmp(entry.kind, "REGISTER") == 0) {
            reg_discard(registry, entry.after.ident);
        } else if (entry.has_before) {
            reg_put(registry, &entry.before);
        }
    }
    *applied = steps;
    return ST_OK;
}
