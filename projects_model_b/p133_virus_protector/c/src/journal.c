#include "common.h"

void jrn_init(Journal *journal) {
    journal->depth = 0;
}

void jrn_push(Journal *journal, const char *operation, const char *id,
              Snapshot before) {
    if (journal->depth >= MAX_JOURNAL) return;
    JournalEntry *entry = &journal->entries[journal->depth];
    snprintf(entry->operation, sizeof(entry->operation), "%s", operation);
    snprintf(entry->id, sizeof(entry->id), "%s", id);
    entry->before = before;
    ++journal->depth;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

int jrn_rollback(Journal *journal, Registry *reg, int requested) {
    int applied = requested < journal->depth ? requested : journal->depth;
    for (int step = 0; step < applied; ++step) {
        JournalEntry entry = journal->entries[journal->depth - 1];
        --journal->depth;
        if (!entry.before.exists) {
            reg_remove(reg, entry.id);
        } else {
            reg_replace(reg, &entry.before.value);
        }
    }
    return applied;
}
