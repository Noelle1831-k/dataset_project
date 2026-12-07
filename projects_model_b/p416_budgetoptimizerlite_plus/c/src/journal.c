#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->revision = 0;
}

static void journal_entry_free(JournalEntry *entry) {
    reg_free(&entry->snapshot);
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; index++) {
        journal_entry_free(&journal->entries[index]);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_capture(Journal *journal, const Registry *registry, const char *label) {
    if (journal->count == MAX_HISTORY) {
        journal_entry_free(&journal->entries[0]);
        memmove(&journal->entries[0], &journal->entries[1],
                (journal->count - 1) * sizeof(JournalEntry));
        journal->count--;
    }
    if (journal->count == journal->capacity) {
        size_t capacity = journal->capacity == 0 ? 4 : journal->capacity * 2;
        JournalEntry *grown = realloc(journal->entries, capacity * sizeof(JournalEntry));
        if (grown == NULL) exit(1);
        journal->entries = grown;
        journal->capacity = capacity;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    reg_snapshot(registry, &entry->snapshot);
    entry->revision = journal->revision;
    strcpy(entry->label, label);
    journal->count++;
    journal->revision++;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        int *restored, int64_t *revision) {
    if (journal->count == 0) return ST_EMPTY;
    size_t requested = (size_t)steps;
    size_t available = requested < journal->count ? requested : journal->count;
    JournalEntry *chosen = &journal->entries[journal->count - available];
    reg_restore(registry, &chosen->snapshot);
    for (size_t index = journal->count - available; index < journal->count; index++) {
        journal_entry_free(&journal->entries[index]);
    }
    journal->count -= available;
    journal->revision++;
    *restored = (int)available;
    *revision = journal->revision;
    return ST_OK;
}
