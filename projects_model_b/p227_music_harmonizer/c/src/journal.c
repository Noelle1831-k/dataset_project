#include "common.h"

static bool journal_reserve(Journal *journal, size_t needed) {
    if (needed <= journal->capacity) {
        return true;
    }
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Snapshot *entries = (Snapshot *)realloc(journal->entries, capacity * sizeof(Snapshot));
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->capacity = capacity;
    return true;
}

void jrn_init(Journal *journal, const Registry *registry) {
    memset(journal, 0, sizeof(Journal));
    jrn_record(journal, registry);
}

int64_t jrn_version(const Journal *journal) {
    return (int64_t)journal->count - 1;
}

int64_t jrn_record(Journal *journal, const Registry *registry) {
    if (!journal_reserve(journal, journal->count + 1)) {
        return -1;
    }
    Snapshot snapshot;
    if (!reg_snapshot(registry, &snapshot)) {
        return -1;
    }
    journal->entries[journal->count] = snapshot;
    ++journal->count;
    return jrn_version(journal);
}

bool jrn_restore(Journal *journal, int64_t version, Registry *registry) {
    if (version < 0 || version >= (int64_t)journal->count) {
        return false;
    }
    const size_t target = (size_t)version;
    reg_restore(registry, &journal->entries[target]);
    for (size_t i = target + 1; i < journal->count; ++i) {
        snapshot_free(&journal->entries[i]);
    }
    journal->count = target + 1;
    return true;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->count; ++i) {
        snapshot_free(&journal->entries[i]);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
