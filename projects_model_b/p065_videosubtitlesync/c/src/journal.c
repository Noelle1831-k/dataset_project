#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->depth; index += 1) {
        free(journal->entries[index].items);
    }
    free(journal->entries);
    memset(journal, 0, sizeof(*journal));
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

static bool jrn_reserve(Journal *journal) {
    if (journal->depth < journal->capacity) {
        return true;
    }
    int capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    Snapshot *entries = realloc(journal->entries, (size_t)capacity * sizeof(Snapshot));
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->capacity = capacity;
    return true;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    Snapshot saved;
    if (!reg_snapshot(registry, &saved)) {
        return false;
    }
    journal->entries[journal->depth] = saved;
    journal->depth += 1;
    return true;
}

bool jrn_can_rollback(const Journal *journal, int64_t steps) {
    return steps >= 1 && steps <= (int64_t)journal->depth;
}

int jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    if (!jrn_can_rollback(journal, steps)) {
        return -1;
    }
    for (int64_t index = 0; index < steps; index += 1) {
        Snapshot *saved = &journal->entries[journal->depth - 1];
        reg_restore_take(registry, saved);
        journal->depth -= 1;
    }
    return reg_count(registry);
}
