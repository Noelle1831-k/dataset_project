#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, JournalKind kind, const char *track_id,
                      const Cue *cue, const Cue *previous) {
    if (journal->count >= journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            journal->entries, (size_t)next * sizeof(JournalEntry));
        if (grown == NULL) {
            return ST_STATE;
        }
        journal->entries = grown;
        journal->capacity = next;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(JournalEntry));
    entry->kind = kind;
    snprintf(entry->track_id, sizeof(entry->track_id), "%s", track_id);
    if (cue != NULL) {
        entry->cue = *cue;
    }
    if (previous != NULL) {
        entry->previous = *previous;
    }
    journal->count += 1;
    return ST_OK;
}

size_t jrn_size(const Journal *journal) {
    return (size_t)journal->count;
}

StatusCode jrn_rewind(Journal *journal, int steps, JournalEntry **out, int *out_count) {
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps < 1 || steps > journal->count) {
        return ST_RANGE;
    }
    JournalEntry *detached = (JournalEntry *)malloc(
        (size_t)steps * sizeof(JournalEntry));
    if (detached == NULL) {
        return ST_STATE;
    }
    for (int index = 0; index < steps; ++index) {
        detached[index] = journal->entries[journal->count - 1];
        journal->count -= 1;
    }
    *out = detached;
    *out_count = steps;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
