#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (int idx = 0; idx < journal->depth; idx += 1) {
        reg_snapshot_free(&journal->frames[idx]);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->depth == journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        if (next > JOURNAL_CAPACITY) {
            next = JOURNAL_CAPACITY;
        }
        if (next == journal->capacity) {
            reg_snapshot_free(&journal->frames[0]);
            memmove(journal->frames, journal->frames + 1,
                    (size_t)(journal->depth - 1) * sizeof(RegistrySnapshot));
            journal->depth -= 1;
        } else {
            RegistrySnapshot *grown = (RegistrySnapshot *)realloc(
                journal->frames, (size_t)next * sizeof(RegistrySnapshot));
            if (grown == NULL) {
                return;
            }
            journal->frames = grown;
            journal->capacity = next;
        }
    }
    journal->frames[journal->depth] = reg_snapshot(registry);
    journal->depth += 1;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    if (journal->depth == 0) {
        return -1;
    }
    int applied = 0;
    while (applied < steps && journal->depth > 0) {
        RegistrySnapshot snapshot = journal->frames[journal->depth - 1];
        journal->depth -= 1;
        reg_restore(registry, &snapshot);
        reg_snapshot_free(&snapshot);
        applied += 1;
    }
    return applied;
}
