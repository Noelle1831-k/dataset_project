#include "common.h"

void jrn_init(Journal *journal, Registry *registry) {
    journal->registry = registry;
    journal->entries = NULL;
    journal->count = 0;
    journal->cap = 0;
}

static bool ensure_entries(Journal *journal) {
    if (journal->count < journal->cap) {
        return true;
    }
    size_t capacity = journal->cap == 0 ? 4 : journal->cap * 2;
    JournalEntry *grown = (JournalEntry *)realloc(journal->entries,
                                                  capacity * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->cap = capacity;
    return true;
}

void jrn_record(Journal *journal, Snapshot snapshot, const char *label) {
    if (!ensure_entries(journal)) {
        snap_free(&snapshot);
        return;
    }
    journal->entries[journal->count].snapshot = snapshot;
    snprintf(journal->entries[journal->count].label,
             sizeof journal->entries[journal->count].label, "%s", label);
    journal->count += 1;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps, int64_t *reverted) {
    *reverted = 0;
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    size_t available = journal->count;
    size_t count = (size_t)steps < available ? (size_t)steps : available;
    size_t target = available - count;
    reg_restore(journal->registry, &journal->entries[target].snapshot);
    for (size_t index = target; index < journal->count; ++index) {
        snap_free(&journal->entries[index].snapshot);
    }
    journal->count = target;
    *reverted = (int64_t)count;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; ++index) {
        snap_free(&journal->entries[index].snapshot);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->cap = 0;
}
