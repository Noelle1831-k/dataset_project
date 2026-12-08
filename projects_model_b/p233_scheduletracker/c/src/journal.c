#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; ++index) {
        snapshot_free(&journal->entries[index]);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *entries = realloc(journal->entries, next * sizeof(Snapshot));
        if (entries == NULL) {
            return ST_NO_MEMORY;
        }
        journal->entries = entries;
        journal->capacity = next;
    }
    Snapshot snapshot;
    StatusCode status = reg_snapshot(registry, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    journal->entries[journal->count] = snapshot;
    journal->count += 1;
    return ST_OK;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    int64_t applied = 0;
    int64_t remaining = steps;
    while (remaining > 0 && journal->count > 0) {
        Snapshot snapshot = journal->entries[journal->count - 1];
        journal->count -= 1;
        reg_restore(registry, &snapshot);
        snapshot_free(&snapshot);
        applied += 1;
        remaining -= 1;
    }
    return applied;
}
