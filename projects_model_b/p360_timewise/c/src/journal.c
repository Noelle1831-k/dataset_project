#include "common.h"

bool jrn_init(JournalLog *journal) {
    journal->capacity = 4;
    journal->count = 0;
    journal->entries = malloc(sizeof(JournalEntry) * (size_t)journal->capacity);
    return journal->entries != NULL;
}

void jrn_free(JournalLog *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(JournalLog *journal, const Snapshot *snapshot, const char *label) {
    if (journal->count == journal->capacity) {
        int grown = journal->capacity * 2;
        JournalEntry *next = realloc(journal->entries, sizeof(JournalEntry) * (size_t)grown);
        if (next == NULL) return false;
        journal->entries = next;
        journal->capacity = grown;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->image = *snapshot;
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    ++journal->count;
    return true;
}

int jrn_size(const JournalLog *journal) {
    return journal->count;
}

StatusCode jrn_rollback(JournalLog *journal, TaskRegistry *registry, int amount,
                        int *remaining) {
    if (amount < 1 || amount > journal->count) return ST_RANGE;
    int start = journal->count - amount;
    reg_restore(registry, &journal->entries[start].image);
    journal->count = start;
    *remaining = start;
    return ST_OK;
}
