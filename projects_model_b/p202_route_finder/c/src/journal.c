#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, JournalKind kind, const Road *road) {
    int i;
    if (journal->count >= MAX_HISTORY) {
        for (i = 1; i < journal->count; ++i) {
            journal->entries[i - 1] = journal->entries[i];
        }
        --journal->count;
    }
    journal->entries[journal->count].kind = kind;
    journal->entries[journal->count].road = *road;
    ++journal->count;
}

StatusCode jrn_rewind(Journal *journal, int64_t count,
                      JournalEntry *undone, int *undone_count) {
    int i;
    int take;
    if (journal->count == 0) {
        return ST_EMPTY_JOURNAL;
    }
    if (count > journal->count) {
        return ST_ROLLBACK_RANGE;
    }
    take = (int)count;
    for (i = 0; i < take; ++i) {
        undone[i] = journal->entries[journal->count - 1 - i];
    }
    journal->count -= take;
    *undone_count = take;
    return ST_OK;
}
