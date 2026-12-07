#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, int action, const char *id, const Layer *before) {
    JournalEntry entry;
    if (journal->depth >= DOM_MAX_HISTORY) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(DOM_MAX_HISTORY - 1) * sizeof(JournalEntry));
        journal->depth = DOM_MAX_HISTORY - 1;
    }
    memset(&entry, 0, sizeof(entry));
    entry.action = action;
    snprintf(entry.id, sizeof(entry.id), "%s", id);
    entry.has_before = before != NULL;
    if (before != NULL) entry.before = dom_clone_layer(before);
    journal->entries[journal->depth] = entry;
    journal->depth += 1;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int64_t actual = 0;
    int64_t replayed = 0;
    if (journal->depth == 0) return -1;
    actual = steps < journal->depth ? steps : journal->depth;
    while (replayed < actual) {
        JournalEntry entry = journal->entries[journal->depth - 1];
        journal->depth -= 1;
        if (entry.action == JRN_CREATE || !entry.has_before) {
            reg_remove(registry, entry.id);
        } else {
            reg_restore(registry, &entry.before);
        }
        replayed += 1;
    }
    return replayed;
}
