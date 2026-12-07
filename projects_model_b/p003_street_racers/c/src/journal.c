#include "common.h"

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const char *label, const Registry *registry) {
    if (journal->count >= SR_JOURNAL_LIMIT) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(JournalEntry) * (size_t)(SR_JOURNAL_LIMIT - 1));
        journal->count = SR_JOURNAL_LIMIT - 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    reg_snapshot(registry, &entry->state);
    journal->count += 1;
}

bool jrn_undo(Journal *journal, Registry *registry, char *label, size_t cap) {
    if (journal->count <= 0) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count - 1];
    reg_restore(registry, &entry->state);
    snprintf(label, cap, "%s", entry->label);
    journal->count -= 1;
    return true;
}
