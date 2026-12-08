#include "common.h"

#define JRN_MIN_CAPACITY 4

static bool jrn_reserve(JournalLog *journal, int needed) {
    if (needed <= journal->capacity) {
        return true;
    }
    int capacity = journal->capacity < JRN_MIN_CAPACITY
                       ? JRN_MIN_CAPACITY
                       : journal->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Registry *snapshots = (Registry *)realloc(
        journal->snapshots, (size_t)capacity * sizeof(Registry)
    );
    if (snapshots == NULL) {
        return false;
    }
    journal->snapshots = snapshots;
    journal->capacity = capacity;
    return true;
}

void jrn_init(JournalLog *journal) {
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
    if (jrn_reserve(journal, 1)) {
        reg_init(&journal->snapshots[0]);
        journal->count = 1;
    }
}

void jrn_free(JournalLog *journal) {
    for (int index = 0; index < journal->count; ++index) {
        reg_free(&journal->snapshots[index]);
    }
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_revision(const JournalLog *journal) {
    return journal->count - 1;
}

bool jrn_commit(JournalLog *journal, const Registry *registry) {
    if (!jrn_reserve(journal, journal->count + 1)) {
        return false;
    }
    if (!reg_clone(&journal->snapshots[journal->count], registry)) {
        return false;
    }
    journal->count += 1;
    return true;
}

bool jrn_restore(JournalLog *journal, int64_t target, Registry *registry) {
    if (target < 0 || target >= journal->count) {
        return false;
    }
    const int selected = (int)target;
    if (!reg_restore(registry, &journal->snapshots[selected])) {
        return false;
    }
    for (int index = selected + 1; index < journal->count; ++index) {
        reg_free(&journal->snapshots[index]);
    }
    journal->count = selected + 1;
    return true;
}
