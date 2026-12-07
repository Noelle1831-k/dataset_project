#include "common.h"

StatusCode jrn_record(Journal *journal, const char *operation, Registry *snapshot) {
    if (snapshot == NULL) return ST_LIMIT;
    if (journal->depth >= MAX_SERIES) {
        reg_free(journal->entries[0].snapshot);
        for (int i = 1; i < journal->depth; ++i) journal->entries[i - 1] = journal->entries[i];
        journal->depth -= 1;
    }
    JournalEntry *entry = &journal->entries[journal->depth];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->operation, operation, sizeof(entry->operation) - 1);
    entry->snapshot = snapshot;
    journal->depth += 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, char *operation, size_t size, Registry **snapshot) {
    if (journal->depth <= 0) return ST_EMPTY;
    journal->depth -= 1;
    JournalEntry *entry = &journal->entries[journal->depth];
    size_t length = strlen(entry->operation);
    if (length >= size) length = size - 1;
    memcpy(operation, entry->operation, length);
    operation[length] = '\0';
    *snapshot = entry->snapshot;
    entry->snapshot = NULL;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->depth; ++i) {
        reg_free(journal->entries[i].snapshot);
        journal->entries[i].snapshot = NULL;
    }
    journal->depth = 0;
}
