#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

StatusCode jrn_push(Journal *journal, const char *kind, int64_t id,
                    const Record *old_record) {
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 16 : journal->cap * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->entries, next * sizeof(JournalEntry));
        if (grown == NULL) return ST_INTERNAL;
        journal->entries = grown;
        journal->cap = next;
    }
    JournalEntry *entry = &journal->entries[journal->len++];
    memset(entry, 0, sizeof(JournalEntry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    entry->id = id;
    entry->had_old = old_record != NULL;
    if (old_record != NULL) entry->old_record = *old_record;
    return ST_OK;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int64_t actual = 0;
    while (actual < steps && journal->len > 0) {
        JournalEntry entry = journal->entries[--journal->len];
        if (entry.had_old) {
            reg_put(registry, &entry.old_record);
        } else {
            reg_discard(registry, entry.id);
        }
        ++actual;
    }
    return actual;
}
