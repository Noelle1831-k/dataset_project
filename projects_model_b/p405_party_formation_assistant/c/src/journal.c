#include "common.h"

Journal *jrn_create(void) {
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) {
        return NULL;
    }
    journal->entries = (Snapshot *)calloc(MAX_JOURNAL, sizeof(Snapshot));
    if (journal->entries == NULL) {
        free(journal);
        return NULL;
    }
    journal->count = 0;
    journal->start = 0;
    return journal;
}

void jrn_destroy(Journal *journal) {
    if (journal == NULL) {
        return;
    }
    free(journal->entries);
    free(journal);
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count < MAX_JOURNAL) {
        int slot = (journal->start + journal->count) % MAX_JOURNAL;
        journal->entries[slot].state = *reg;
        journal->count += 1;
        return true;
    }
    journal->entries[journal->start].state = *reg;
    journal->start = (journal->start + 1) % MAX_JOURNAL;
    return true;
}

int jrn_rollback(Journal *journal, Registry *reg, int steps) {
    int applied = 0;
    while (applied < steps && journal->count > 0) {
        journal->count -= 1;
        int slot = (journal->start + journal->count) % MAX_JOURNAL;
        *reg = journal->entries[slot].state;
        ++applied;
    }
    return applied;
}
