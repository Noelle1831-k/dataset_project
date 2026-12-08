#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_clear(Journal *journal) {
    journal->depth = 0;
}

bool jrn_push(Journal *journal, const Snapshot *snapshot) {
    if (journal->depth == journal->capacity) {
        int grown_capacity = journal->capacity == 0 ? 32
            : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(
            journal->frames, sizeof(Snapshot) * (size_t)grown_capacity);
        if (grown == NULL) {
            return false;
        }
        journal->frames = grown;
        journal->capacity = grown_capacity;
    }
    journal->frames[journal->depth] = *snapshot;
    ++journal->depth;
    return true;
}

const Snapshot *jrn_undo(Journal *journal, int64_t amount,
                         const char **error) {
    if (amount < 1) {
        *error = "BAD_ARG";
        return NULL;
    }
    if (journal->depth == 0) {
        *error = "NO_HISTORY";
        return NULL;
    }
    if (amount > (int64_t)journal->depth) {
        *error = "ROLLBACK_RANGE";
        return NULL;
    }
    journal->depth -= (int)amount;
    return &journal->frames[journal->depth];
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

void jrn_free(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}
