#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record_create(Journal *journal, const char *ident) {
    if (journal->count >= MAX_JOURNAL) return;
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    memcpy(entry->kind, "CREATE", sizeof("CREATE"));
    memcpy(entry->ident, ident, strlen(ident) + 1);
    entry->has_snapshot = false;
    journal->count++;
}

void jrn_record_update(Journal *journal, const Dataset *dataset) {
    if (journal->count >= MAX_JOURNAL) return;
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    memcpy(entry->kind, "UPDATE", sizeof("UPDATE"));
    memcpy(entry->ident, dataset->id, strlen(dataset->id) + 1);
    dom_clone(&entry->snapshot, dataset);
    entry->has_snapshot = true;
    journal->count++;
}

void jrn_record_remove(Journal *journal, const Dataset *dataset) {
    if (journal->count >= MAX_JOURNAL) return;
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    memcpy(entry->kind, "REMOVE", sizeof("REMOVE"));
    memcpy(entry->ident, dataset->id, strlen(dataset->id) + 1);
    dom_clone(&entry->snapshot, dataset);
    entry->has_snapshot = true;
    journal->count++;
}

int jrn_count(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (steps < 1 || steps > journal->count) return -1;
    int restored = 0;
    while (restored < steps) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        if (strcmp(entry->kind, "CREATE") == 0) {
            reg_remove(registry, entry->ident);
        } else if (entry->has_snapshot) {
            reg_put(registry, &entry->snapshot);
        }
        journal->count--;
        restored++;
    }
    return restored;
}
