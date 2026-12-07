#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

static bool reserve_entries(Journal *journal, int needed) {
    if (needed <= journal->cap) {
        return true;
    }
    int cap = journal->cap == 0 ? 16 : journal->cap;
    while (cap < needed) {
        cap *= 2;
    }
    Snapshot *grown = (Snapshot *)realloc(journal->entries,
                                          (size_t)cap * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->cap = cap;
    return true;
}

void jrn_record(Journal *journal, const Snapshot *snap) {
    if (!reserve_entries(journal, journal->depth + 1)) {
        return;
    }
    journal->entries[journal->depth] = *snap;
    journal->depth += 1;
}

StatusCode jrn_rollback(Journal *journal, int count, Snapshot *base, int *undone) {
    if (journal->depth == 0) {
        return ST_EMPTY;
    }
    if (count < 1) {
        return ST_BAD_ARG;
    }
    const int take = count < journal->depth ? count : journal->depth;
    *base = journal->entries[journal->depth - take];
    *undone = take;
    return ST_OK;
}

void jrn_discard(Journal *journal, int count) {
    for (int index = 0; index < count && journal->depth > 0; ++index) {
        journal->depth -= 1;
        snap_free(&journal->entries[journal->depth]);
    }
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

void jrn_free(Journal *journal) {
    jrn_discard(journal, journal->depth);
    free(journal->entries);
    journal->entries = NULL;
    journal->cap = 0;
}
