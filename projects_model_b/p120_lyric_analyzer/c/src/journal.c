#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
    journal->limit = MAX_JOURNAL;
}

void jrn_record(Journal *journal, const Song *before, const char *sid) {
    if (journal->count >= journal->limit) {
        for (int i = 0; i + 1 < journal->count; i++) {
            journal->entries[i] = journal->entries[i + 1];
        }
        journal->count--;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->has_before = (before != NULL);
    if (before != NULL) dom_clone(&entry->before, before);
    strcpy(entry->sid, sid);
    journal->count++;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        int *restored, int *remaining) {
    if (steps > journal->count) return ST_EMPTY;
    int replayed = 0;
    while (replayed < steps) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        if (entry->has_before) {
            reg_put(registry, &entry->before);
        } else {
            reg_remove(registry, entry->sid);
        }
        journal->count--;
        replayed++;
    }
    *restored = replayed;
    *remaining = journal->count;
    return ST_OK;
}
