#include "common.h"

void jrn_init(JournalLog *journal)
{
    journal->cap = 8;
    journal->count = 1;
    journal->snaps = (Snapshot *)malloc((size_t)journal->cap * sizeof(Snapshot));
    if (journal->snaps == NULL) {
        journal->cap = 0;
        journal->count = 0;
        return;
    }
    journal->snaps[0].segs = NULL;
    journal->snaps[0].count = 0;
    journal->snaps[0].rev = 0;
}

void jrn_free(JournalLog *journal)
{
    int i;
    for (i = 0; i < journal->count; i++) {
        snap_free(&journal->snaps[i]);
    }
    free(journal->snaps);
    journal->snaps = NULL;
    journal->count = 0;
    journal->cap = 0;
}

static StatusCode jrn_reserve(JournalLog *journal, int needed)
{
    int cap;
    Snapshot *grown;
    if (needed <= journal->cap) {
        return ST_OK;
    }
    cap = journal->cap == 0 ? 8 : journal->cap;
    while (cap < needed) {
        cap *= 2;
    }
    grown = (Snapshot *)realloc(journal->snaps, (size_t)cap * sizeof(Snapshot));
    if (grown == NULL) {
        return ST_EMPTY;
    }
    journal->snaps = grown;
    journal->cap = cap;
    return ST_OK;
}

void jrn_record(JournalLog *journal, Snapshot *snap)
{
    if (jrn_reserve(journal, journal->count + 1) != ST_OK) {
        snap_free(snap);
        return;
    }
    journal->snaps[journal->count].segs = snap->segs;
    journal->snaps[journal->count].count = snap->count;
    journal->snaps[journal->count].rev = snap->rev;
    snap->segs = NULL;
    snap->count = 0;
    journal->count += 1;
}

int64_t jrn_depth(const JournalLog *journal)
{
    return (int64_t)journal->count - 1;
}

bool jrn_can_rewind(const JournalLog *journal, int64_t steps)
{
    if (steps < 1) {
        return false;
    }
    return steps <= jrn_depth(journal);
}

Snapshot *jrn_rewind(JournalLog *journal, int64_t steps)
{
    int keep = journal->count - (int)steps;
    int i;
    for (i = keep; i < journal->count; i++) {
        snap_free(&journal->snaps[i]);
    }
    journal->count = keep;
    return &journal->snaps[journal->count - 1];
}
