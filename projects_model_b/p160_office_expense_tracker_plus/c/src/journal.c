#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(JournalLog *journal) {
    for (size_t index = 0; index < journal->count; ++index) {
        reg_snapshot_free(&journal->snapshots[index]);
    }
    free(journal->snapshots);
    memset(journal, 0, sizeof(*journal));
}

static bool ensure_journal_capacity(JournalLog *journal, size_t needed) {
    if (needed <= journal->capacity) {
        return true;
    }
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    RegistrySnapshot *grown = (RegistrySnapshot *)realloc(
        journal->snapshots, capacity * sizeof(RegistrySnapshot));
    if (grown == NULL) {
        return false;
    }
    journal->snapshots = grown;
    journal->capacity = capacity;
    return true;
}

bool jrn_record(JournalLog *journal, const Registry *registry) {
    if (!ensure_journal_capacity(journal, journal->count + 1)) {
        return false;
    }
    if (!reg_snapshot(registry, &journal->snapshots[journal->count])) {
        return false;
    }
    journal->count += 1;
    if (journal->count > JOURNAL_CAP) {
        reg_snapshot_free(&journal->snapshots[0]);
        memmove(&journal->snapshots[0], &journal->snapshots[1],
                (journal->count - 1) * sizeof(RegistrySnapshot));
        journal->count -= 1;
    }
    return true;
}

int jrn_rollback(JournalLog *journal, Registry *registry, int steps) {
    int actual = steps;
    if ((size_t)actual > journal->count) {
        actual = (int)journal->count;
    }
    for (int index = 0; index < actual; ++index) {
        RegistrySnapshot *snapshot = &journal->snapshots[journal->count - 1];
        reg_restore(registry, snapshot);
        reg_snapshot_free(snapshot);
        journal->count -= 1;
    }
    return actual;
}
