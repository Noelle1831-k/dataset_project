#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

StatusCode jrn_record(Journal *journal, const JournalEntry *entry) {
    if (journal->count >= MAX_JOURNAL) {
        return ST_BAD_ARG;
    }
    journal->entries[journal->count] = *entry;
    journal->count += 1;
    return ST_OK;
}

bool jrn_pop(Journal *journal, JournalEntry *out) {
    if (journal->count <= 0) {
        return false;
    }
    journal->count -= 1;
    *out = journal->entries[journal->count];
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
