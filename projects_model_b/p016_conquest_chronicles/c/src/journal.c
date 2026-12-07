#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; index++) {
        snapshot_free(&journal->entries[index]);
    }
    free(journal->entries);
    jrn_init(journal);
}

static bool jrn_reserve(Journal *journal, size_t need) {
    if (need <= journal->cap) {
        return true;
    }
    size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
    while (next < need) {
        next *= 2;
    }
    Snapshot *grown = (Snapshot *)realloc(
        journal->entries, next * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->cap = next;
    return true;
}

bool jrn_record(Journal *journal, Registry *registry) {
    Snapshot snapshot;
    if (!reg_capture(registry, &snapshot)) {
        return false;
    }
    if (!jrn_reserve(journal, journal->count + 1)) {
        snapshot_free(&snapshot);
        return false;
    }
    if (journal->count == HISTORY_MAX) {
        snapshot_free(&journal->entries[0]);
        memmove(journal->entries, journal->entries + 1,
                (journal->count - 1) * sizeof(Snapshot));
        journal->count--;
    }
    journal->entries[journal->count] = snapshot;
    journal->count++;
    return true;
}

int jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                 size_t *depth) {
    if (steps < 0 || steps > (int64_t)journal->count) {
        return -1;
    }
    for (int64_t index = 0; index < steps; index++) {
        Snapshot *snapshot = &journal->entries[journal->count - 1];
        if (!reg_restore(registry, snapshot)) {
            return -1;
        }
        snapshot_free(snapshot);
        journal->count--;
    }
    *depth = journal->count;
    return 0;
}
