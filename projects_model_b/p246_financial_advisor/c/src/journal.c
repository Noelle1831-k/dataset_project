#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->cap = 0;
}

int jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count >= journal->cap) {
        int next_cap = journal->cap == 0 ? 16 : journal->cap * 2;
        if (next_cap > MAX_JOURNAL_CAP) {
            next_cap = MAX_JOURNAL_CAP;
        }
        if (journal->count >= next_cap) {
            return 0;
        }
        Registry *grown = realloc(journal->entries, (size_t)next_cap * sizeof(Registry));
        if (grown == NULL) {
            return 0;
        }
        journal->entries = grown;
        journal->cap = next_cap;
    }
    journal->entries[journal->count] = *registry;
    journal->count += 1;
    return 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    int reverted = 0;
    while (reverted < steps && journal->count > 0) {
        journal->count -= 1;
        reg_restore(registry, &journal->entries[journal->count]);
        reverted += 1;
    }
    return reverted;
}
