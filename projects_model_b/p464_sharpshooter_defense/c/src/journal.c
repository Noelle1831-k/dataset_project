#include "common.h"

int jrn_init(Journal *journal, Registry *storage, int capacity) {
    journal->snapshots = storage;
    journal->count = 0;
    journal->capacity = capacity;
    return capacity;
}

void jrn_reset(Journal *journal) {
    journal->count = 0;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count >= journal->capacity) {
        memmove(&journal->snapshots[0], &journal->snapshots[1],
                (size_t)(journal->capacity - 1) * sizeof(Registry));
        journal->count = journal->capacity - 1;
    }
    journal->snapshots[journal->count] = *registry;
    journal->count++;
    return true;
}

bool jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int target;
    if (steps <= 0 || steps > journal->count) {
        return false;
    }
    target = journal->count - steps;
    *registry = journal->snapshots[target];
    journal->count = target;
    return true;
}
