#include "common.h"

int jrn_size(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, const char *kind, const Book *book, const char *id) {
    if (journal->count >= MAX_JOURNAL) {
        for (int i = 1; i < journal->count; i++) {
            journal->entries[i - 1] = journal->entries[i];
        }
        journal->count--;
    }
    JournalEntry *entry = &journal->entries[journal->count++];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->kind, kind, sizeof(entry->kind) - 1);
    strncpy(entry->id, id, sizeof(entry->id) - 1);
    if (book != NULL) {
        entry->has_book = true;
        dom_copy_book(&entry->previous, book);
    }
}

int jrn_rollback(Journal *journal, Registry *registry, int count) {
    int restored = 0;
    while (restored < count && journal->count > 0) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        if (strcmp(entry->kind, "REGISTER") == 0) {
            reg_remove(registry, entry->id);
        } else if (entry->has_book) {
            reg_restore(registry, &entry->previous);
        }
        journal->count--;
        restored++;
    }
    return restored;
}
