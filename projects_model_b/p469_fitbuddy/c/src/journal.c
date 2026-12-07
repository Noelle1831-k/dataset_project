#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 0;
}

void jrn_record(JournalLog *journal, const char *kind, const char *uid,
                const User *before) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->uid, sizeof(entry->uid), "%s", uid);
    entry->before = NULL;
    if (before != NULL) {
        entry->before = malloc(sizeof(User));
        if (entry->before != NULL) {
            *entry->before = *before;
        }
    }
    journal->count++;
}

int jrn_size(const JournalLog *journal) {
    return journal->count;
}

StatusCode jrn_rollback(JournalLog *journal, Registry *registry,
                        int64_t requested, int64_t *applied) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    int64_t available = journal->count;
    int64_t steps = requested < available ? requested : available;
    for (int64_t step = 0; step < steps; step++) {
        journal->count--;
        JournalEntry *entry = &journal->entries[journal->count];
        if (entry->before == NULL) {
            reg_remove(registry, entry->uid);
        } else {
            (void)reg_put(registry, entry->before);
            free(entry->before);
            entry->before = NULL;
        }
    }
    *applied = steps;
    return ST_OK;
}
