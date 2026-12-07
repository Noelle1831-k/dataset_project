#include "common.h"

Journal *jrn_create(void) {
    Journal *journal = (Journal *)malloc(sizeof(Journal));
    if (journal != NULL) {
        journal->count = 0;
    }
    return journal;
}

void jrn_destroy(Journal *journal) {
    free(journal);
}

void jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count >= MAX_HISTORY) {
        memmove(&journal->snapshots[0], &journal->snapshots[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Snapshot));
        journal->count = MAX_HISTORY - 1;
    }
    journal->snapshots[journal->count] = *reg;
    journal->count += 1;
}

int jrn_count(const Journal *journal) {
    return journal->count;
}

bool jrn_can_rollback(const Journal *journal, int steps) {
    return steps >= 1 && steps <= journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int steps, Snapshot *restored) {
    int index;
    Snapshot state;
    if (!jrn_can_rollback(journal, steps)) {
        return ST_NO_HISTORY;
    }
    index = journal->count - steps;
    state = journal->snapshots[index];
    journal->count = index;
    *reg = state;
    *restored = state;
    return ST_OK;
}
