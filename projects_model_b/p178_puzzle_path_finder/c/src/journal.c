#include "common.h"

void jrn_clear(Journal *journal) {
    journal->depth = 0;
}

void jrn_push(Journal *journal, const Snapshot *snap) {
    if (journal->depth >= MAX_DEPTH) {
        for (int i = 1; i < journal->depth; i++) {
            journal->entries[i - 1] = journal->entries[i];
        }
        journal->depth--;
    }
    journal->entries[journal->depth] = *snap;
    journal->depth++;
}

int jrn_pop(Journal *journal, Snapshot *snap) {
    if (journal->depth == 0) {
        return 0;
    }
    journal->depth--;
    *snap = journal->entries[journal->depth];
    return 1;
}

int jrn_replay(Journal *journal, int steps, Snapshot *restored) {
    int taken = 0;
    while (taken < steps && journal->depth > 0) {
        journal->depth--;
        *restored = journal->entries[journal->depth];
        taken++;
    }
    return taken;
}
