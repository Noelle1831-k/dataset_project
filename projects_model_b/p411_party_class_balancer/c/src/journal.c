#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(JournalLog *journal, const Registry *reg) {
    if (journal->depth >= MAX_JOURNAL) {
        return false;
    }
    Registry *snapshot = (Registry *)malloc(sizeof(Registry));
    if (snapshot == NULL) {
        return false;
    }
    reg_snapshot(reg, snapshot);
    journal->states[journal->depth] = snapshot;
    journal->depth++;
    return true;
}

int jrn_depth(const JournalLog *journal) {
    return journal->depth;
}

int jrn_rollback(JournalLog *journal, Registry *reg, int64_t amount) {
    if (journal->depth == 0) {
        return 0;
    }
    int applied = (int)amount;
    if (applied > journal->depth) {
        applied = journal->depth;
    }
    int first = journal->depth - applied;
    reg_restore(reg, journal->states[first]);
    for (int i = first; i < journal->depth; i++) {
        free(journal->states[i]);
        journal->states[i] = NULL;
    }
    journal->depth = first;
    return applied;
}

void jrn_dispose(JournalLog *journal) {
    for (int i = 0; i < journal->depth; i++) {
        free(journal->states[i]);
        journal->states[i] = NULL;
    }
    journal->depth = 0;
}
