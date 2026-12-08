#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

int jrn_push(Journal *journal, int64_t rid, bool existed, const Record *image) {
    if (journal->count >= JOURNAL_CAPACITY) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(JournalEntry) * (JOURNAL_CAPACITY - 1));
        journal->count = JOURNAL_CAPACITY - 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->rid = rid;
    entry->existed = existed;
    entry->image = *image;
    journal->count += 1;
    return journal->count;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

const JournalEntry *jrn_pop(Journal *journal) {
    if (journal->count <= 0) {
        return NULL;
    }
    journal->count -= 1;
    return &journal->entries[journal->count];
}
