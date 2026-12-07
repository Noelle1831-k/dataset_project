#include "common.h"

static bool reserve_entries(Journal *journal, int needed) {
    if (needed <= journal->capacity) {
        return true;
    }
    int capacity = journal->capacity == 0 ? 4 : journal->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    JournalEntry *entries = (JournalEntry *)realloc(
        journal->entries, (size_t)capacity * sizeof(JournalEntry));
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->capacity = capacity;
    return true;
}

void jrn_init(Journal *journal, int limit) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
    journal->limit = limit;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        reg_snapshot_free(&journal->entries[index].state);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, const char *label, Registry *registry) {
    if (journal->count >= journal->limit) {
        reg_snapshot_free(&journal->entries[0].state);
        for (int index = 1; index < journal->count; ++index) {
            journal->entries[index - 1] = journal->entries[index];
        }
        journal->count -= 1;
    }
    if (!reserve_entries(journal, journal->count + 1)) {
        return ST_LIMIT;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    reg_snapshot_capture(registry, &entry->state);
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_undo(Journal *journal, int64_t steps, Registry *registry) {
    if (steps < 1 || steps > (int64_t)journal->count) {
        return ST_NO_HISTORY;
    }
    int keep = journal->count - (int)steps;
    reg_restore(registry, &journal->entries[keep].state);
    for (int index = keep; index < journal->count; ++index) {
        reg_snapshot_free(&journal->entries[index].state);
    }
    journal->count = keep;
    return ST_OK;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
