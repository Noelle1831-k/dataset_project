#include "common.h"

void jrn_init(Journal *journal, Registry *registry) {
    memset(journal, 0, sizeof(*journal));
    journal->registry = registry;
}

void jrn_record(Journal *journal) {
    if (journal->depth == JOURNAL_CAP) {
        free(journal->slots[0]);
        memmove(&journal->slots[0], &journal->slots[1],
                sizeof(Registry *) * (JOURNAL_CAP - 1));
        journal->depth = JOURNAL_CAP - 1;
    }
    Registry *slot = (Registry *)malloc(sizeof(Registry));
    if (slot == NULL) {
        return;
    }
    memcpy(slot, journal->registry, sizeof(Registry));
    journal->slots[journal->depth] = slot;
    journal->depth++;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

bool jrn_can_undo(const Journal *journal, int steps) {
    return steps >= 1 && steps <= journal->depth;
}

int jrn_undo(Journal *journal, int steps) {
    int first = journal->depth - steps;
    memcpy(journal->registry, journal->slots[first], sizeof(Registry));
    for (int i = first; i < journal->depth; i++) {
        free(journal->slots[i]);
        journal->slots[i] = NULL;
    }
    journal->depth = first;
    return journal->depth;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->depth; i++) {
        free(journal->slots[i]);
        journal->slots[i] = NULL;
    }
    journal->depth = 0;
}
