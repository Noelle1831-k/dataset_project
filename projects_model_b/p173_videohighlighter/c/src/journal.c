#include "common.h"

void jrn_init(Journal *journal) {
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    int index = 0;
    for (; index < journal->count; index += 1) {
        reg_free(&journal->snapshots[index]);
    }
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count == journal->capacity) {
        int next_cap = journal->capacity == 0 ? 4 : journal->capacity * 2;
        Registry *grown =
            realloc(journal->snapshots, (size_t)next_cap * sizeof(Registry));
        if (grown == NULL) {
            return false;
        }
        journal->snapshots = grown;
        journal->capacity = next_cap;
    }
    if (!reg_clone(&journal->snapshots[journal->count], registry)) {
        return false;
    }
    journal->count += 1;
    return true;
}

bool jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    int position = journal->count - steps;
    reg_free(registry);
    *registry = journal->snapshots[position];
    int index = position + 1;
    for (; index < journal->count; index += 1) {
        reg_free(&journal->snapshots[index]);
    }
    journal->count = position;
    return true;
}
