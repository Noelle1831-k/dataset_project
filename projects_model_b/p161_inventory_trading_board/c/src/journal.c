#include "common.h"

void jrn_init(Journal *journal) {
    if (journal == NULL) {
        return;
    }
    journal->snaps = (Registry **)malloc(sizeof(Registry *) * P161_MAX_JOURNAL);
    journal->capacity = journal->snaps == NULL ? 0 : P161_MAX_JOURNAL;
    journal->count = 0;
}

void jrn_destroy(Journal *journal) {
    if (journal == NULL || journal->snaps == NULL) {
        return;
    }
    for (int i = 0; i < journal->count; i++) {
        free(journal->snaps[i]);
        journal->snaps[i] = NULL;
    }
    free(journal->snaps);
    journal->snaps = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_capture(Journal *journal, const Registry *registry) {
    // Record the pre-mutation state; the oldest entry ages out when full.
    if (journal == NULL || registry == NULL || journal->capacity == 0) {
        return;
    }
    if (journal->count >= journal->capacity) {
        free(journal->snaps[0]);
        for (int i = 0; i + 1 < journal->count; i++) {
            journal->snaps[i] = journal->snaps[i + 1];
        }
        journal->count -= 1;
    }
    Registry *copy = (Registry *)malloc(sizeof(Registry));
    if (copy == NULL) {
        return;
    }
    *copy = *registry;
    journal->snaps[journal->count] = copy;
    journal->count += 1;
}

int jrn_depth(const Journal *journal) {
    return journal == NULL ? 0 : journal->count;
}

bool jrn_can_replay(const Journal *journal, int64_t steps) {
    if (journal == NULL || steps < 1) {
        return false;
    }
    return steps <= (int64_t)journal->count;
}

int jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                 bool *ok) {
    // Restore the snapshot that precedes the last `steps` mutations.
    if (journal == NULL || registry == NULL || ok == NULL) {
        if (ok != NULL) {
            *ok = false;
        }
        return 0;
    }
    int stored = journal->count;
    if (steps < 1 || steps > (int64_t)stored) {
        *ok = false;
        return 0;
    }
    int target = stored - (int)steps;
    *registry = *journal->snaps[target];
    for (int i = target; i < stored; i++) {
        free(journal->snaps[i]);
        journal->snaps[i] = NULL;
    }
    journal->count = target;
    *ok = true;
    return target;
}
