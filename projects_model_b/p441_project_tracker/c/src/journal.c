#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; i++) {
        free(journal->entries[i].snapshot);
    }
    free(journal->entries);
    jrn_init(journal);
}

static bool jrn_grow(Journal *journal) {
    if (journal->count < journal->capacity) {
        return true;
    }
    int next = journal->capacity == 0 ? 16 : journal->capacity * 2;
    JournalEntry *entries = (JournalEntry *)realloc(journal->entries,
                                                    (size_t)next * sizeof(JournalEntry));
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->capacity = next;
    return true;
}

StatusCode jrn_record(Journal *journal, const char *verb, const char *pid,
                      Project *snapshot, int snapshot_count) {
    if (!jrn_grow(journal)) {
        free(snapshot);
        return ST_BAD_ARG;
    }
    JournalEntry *entry = &journal->entries[journal->count++];
    snprintf(entry->verb, sizeof(entry->verb), "%s", verb);
    snprintf(entry->pid, sizeof(entry->pid), "%s", pid);
    entry->snapshot = snapshot;
    entry->snapshot_count = snapshot_count;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int count, Project **state, int *state_count) {
    if (count < 1) {
        return ST_BAD_ARG;
    }
    if (count > journal->count) {
        return ST_EMPTY;
    }
    int anchor = journal->count - count;
    *state = journal->entries[anchor].snapshot;
    *state_count = journal->entries[anchor].snapshot_count;
    for (int i = anchor + 1; i < journal->count; i++) {
        free(journal->entries[i].snapshot);
    }
    journal->count = anchor;
    return ST_OK;
}
