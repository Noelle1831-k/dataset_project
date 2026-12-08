#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

bool jrn_record(Journal *journal, const char *cid, const Snapshot *snapshot) {
    if (journal->count >= MAX_JOURNAL) return false;
    JournalEntry *entry = &journal->entries[journal->count];
    strcpy(entry->cid, cid);
    entry->snapshot = *snapshot;
    journal->count += 1;
    return true;
}

bool jrn_rollback(Journal *journal, const char *cid, Snapshot *out) {
    for (int i = journal->count - 1; i >= 0; --i) {
        if (strcmp(journal->entries[i].cid, cid) == 0) {
            *out = journal->entries[i].snapshot;
            for (int j = i; j + 1 < journal->count; ++j) {
                journal->entries[j] = journal->entries[j + 1];
            }
            journal->count -= 1;
            return true;
        }
    }
    return false;
}

int jrn_depth(const Journal *journal, const char *cid) {
    int depth = 0;
    for (int i = 0; i < journal->count; ++i) {
        if (strcmp(journal->entries[i].cid, cid) == 0) depth += 1;
    }
    return depth;
}
