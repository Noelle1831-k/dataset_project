#include "common.h"

void jrn_init(Journal *journal) {
    journal->depth = 0;
}

void jrn_record_add(Journal *journal, const Trip *trip) {
    JournalEntry *entry;
    if (journal->depth >= JOURNAL_CAP) return;
    entry = &journal->entries[journal->depth++];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "add");
    snprintf(entry->id, sizeof(entry->id), "%s", trip->id);
    entry->has_snapshot = false;
}

void jrn_record_update(Journal *journal, const Trip *before) {
    JournalEntry *entry;
    if (journal->depth >= JOURNAL_CAP) return;
    entry = &journal->entries[journal->depth++];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "update");
    snprintf(entry->id, sizeof(entry->id), "%s", before->id);
    entry->has_snapshot = true;
    entry->snapshot = *before;
}

void jrn_record_remove(Journal *journal, const Trip *before) {
    JournalEntry *entry;
    if (journal->depth >= JOURNAL_CAP) return;
    entry = &journal->entries[journal->depth++];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "remove");
    snprintf(entry->id, sizeof(entry->id), "%s", before->id);
    entry->has_snapshot = true;
    entry->snapshot = *before;
}

StatusCode jrn_rollback(Registry *registry, Journal *journal, int steps) {
    int i;
    if (steps < 1 || steps > journal->depth) return ST_EMPTY;
    for (i = 0; i < steps; i++) {
        JournalEntry entry = journal->entries[journal->depth - 1];
        journal->depth--;
        if (strcmp(entry.kind, "add") == 0) {
            reg_restore(registry, entry.id, NULL);
        } else {
            reg_restore(registry, entry.id, &entry.snapshot);
        }
    }
    return ST_OK;
}
