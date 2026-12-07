#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_push(Journal *journal, const JournalEntry *entry) {
    if (journal->count >= MAX_JOURNAL) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(JournalEntry) * (size_t)(MAX_JOURNAL - 1));
        journal->count = MAX_JOURNAL - 1;
    }
    journal->entries[journal->count] = *entry;
    journal->count++;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count <= 0) {
        return false;
    }
    journal->count--;
    *out = journal->entries[journal->count];
    return true;
}

bool jrn_empty(const Journal *journal) {
    return journal->count == 0;
}
