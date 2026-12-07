#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, const Snapshot *snapshot, const char *label) {
    JournalEntry *grown;
    int next_capacity;
    if (journal->count >= journal->capacity) {
        next_capacity = journal->capacity == 0 ? 64 : journal->capacity * 2;
        grown = realloc(journal->entries, (size_t)next_capacity * sizeof(JournalEntry));
        if (grown == NULL) {
            return ST_EMPTY;
        }
        journal->entries = grown;
        journal->capacity = next_capacity;
    }
    journal->entries[journal->count].snapshot = *snapshot;
    snprintf(journal->entries[journal->count].label,
             sizeof(journal->entries[journal->count].label), "%s", label);
    journal->count += 1;
    return ST_OK;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_can_rewind(const Journal *journal, int64_t steps) {
    return steps > 0 && steps <= (int64_t)journal->count;
}

StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out) {
    int target;
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (!jrn_can_rewind(journal, steps)) {
        return ST_RANGE;
    }
    target = journal->count - (int)steps;
    *out = journal->entries[target].snapshot;
    for (int i = target + 1; i < journal->count; ++i) {
        snap_free(&journal->entries[i].snapshot);
    }
    journal->count = target;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; ++i) {
        snap_free(&journal->entries[i].snapshot);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
