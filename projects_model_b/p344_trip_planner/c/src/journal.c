#include "common.h"

static StatusCode jrn_reserve(JournalLog *journal, size_t wanted) {
    if (wanted <= journal->capacity) return ST_OK;
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    while (capacity < wanted) capacity *= 2;
    JournalEntry *entries = realloc(journal->entries, capacity * sizeof(JournalEntry));
    if (entries == NULL) return ST_EMPTY;
    journal->entries = entries;
    journal->capacity = capacity;
    return ST_OK;
}

StatusCode jrn_init(JournalLog *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
    return jrn_reserve(journal, 8);
}

void jrn_free(JournalLog *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(JournalLog *journal, int had_before,
                      const Route *before, const Route *after) {
    if (jrn_reserve(journal, journal->count + 1) != ST_OK) return ST_EMPTY;
    JournalEntry *entry = &journal->entries[journal->count++];
    entry->had_before = had_before;
    entry->before = *before;
    entry->after = *after;
    return ST_OK;
}

size_t jrn_size(const JournalLog *journal) {
    return journal->count;
}

int64_t jrn_rollback(JournalLog *journal, Registry *registry, int64_t steps) {
    int64_t done = 0;
    while (done < steps && journal->count > 0) {
        JournalEntry entry = journal->entries[--journal->count];
        if (entry.had_before) {
            reg_put(registry, &entry.before);
        } else {
            reg_remove(registry, entry.after.id);
        }
        done++;
    }
    return done;
}
