#include "common.h"

Journal *jrn_create(size_t limit) {
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) return NULL;
    journal->limit = limit == 0 ? 1000 : limit;
    return journal;
}

void jrn_free(Journal *journal) {
    if (journal == NULL) return;
    free(journal->items);
    free(journal);
}

void jrn_record(Journal *journal, const char *id, bool had, const Book *previous) {
    if (journal->count == journal->limit && journal->count > 0) {
        memmove(&journal->items[0], &journal->items[1],
                (journal->count - 1) * sizeof(JournalEntry));
        --journal->count;
    }
    if (journal->count == journal->capacity) {
        size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(journal->items,
                                                      capacity * sizeof(JournalEntry));
        if (grown == NULL) return;
        journal->items = grown;
        journal->capacity = capacity;
    }
    memset(&journal->items[journal->count], 0, sizeof(JournalEntry));
    snprintf(journal->items[journal->count].id,
             sizeof(journal->items[journal->count].id), "%s", id);
    journal->items[journal->count].had = had;
    if (had && previous != NULL) {
        journal->items[journal->count].previous = *previous;
    }
    ++journal->count;
}

size_t jrn_depth(Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, int64_t steps, Registry *registry) {
    int applied = 0;
    while (applied < steps && journal->count > 0) {
        JournalEntry entry = journal->items[journal->count - 1];
        --journal->count;
        reg_restore(registry, entry.id, entry.had, &entry.previous);
        ++applied;
    }
    return applied;
}
