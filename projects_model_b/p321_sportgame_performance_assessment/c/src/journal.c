#include "common.h"

void jrn_init(Journal *journal)
{
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

static void jrn_release_snapshot(Snapshot *snapshot)
{
    free(snapshot->athletes);
    free(snapshot->records);
    snapshot->athletes = NULL;
    snapshot->records = NULL;
}

void jrn_free(Journal *journal)
{
    for (int index = 0; index < journal->depth; index++) {
        jrn_release_snapshot(&journal->items[index]);
    }
    free(journal->items);
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

bool jrn_capture(Journal *journal, const Registry *registry)
{
    if (journal->depth == journal->capacity) {
        int capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *items = realloc(journal->items, sizeof(Snapshot) * (size_t)capacity);
        if (items == NULL) {
            return false;
        }
        journal->items = items;
        journal->capacity = capacity;
    }
    Snapshot snapshot;
    snapshot.athlete_count = registry->athlete_count;
    snapshot.record_count = registry->record_count;
    snapshot.next_rec = registry->next_rec;
    snapshot.athletes = NULL;
    snapshot.records = NULL;
    if (snapshot.athlete_count > 0) {
        snapshot.athletes = malloc(sizeof(Athlete) * (size_t)snapshot.athlete_count);
    }
    if (snapshot.record_count > 0) {
        snapshot.records = malloc(sizeof(Record) * (size_t)snapshot.record_count);
    }
    if ((snapshot.athlete_count > 0 && snapshot.athletes == NULL) ||
        (snapshot.record_count > 0 && snapshot.records == NULL)) {
        jrn_release_snapshot(&snapshot);
        return false;
    }
    if (snapshot.athlete_count > 0) {
        memcpy(snapshot.athletes, registry->athletes,
               sizeof(Athlete) * (size_t)snapshot.athlete_count);
    }
    if (snapshot.record_count > 0) {
        memcpy(snapshot.records, registry->records,
               sizeof(Record) * (size_t)snapshot.record_count);
    }
    journal->items[journal->depth] = snapshot;
    journal->depth++;
    return true;
}

int jrn_depth(const Journal *journal)
{
    return journal->depth;
}

StatusCode jrn_check(const Journal *journal, i64 steps)
{
    if (journal->depth == 0) {
        return ST_EMPTY;
    }
    if (steps < 1 || steps > journal->depth) {
        return ST_RANGE;
    }
    return ST_OK;
}

bool jrn_undo(Journal *journal, Registry *registry, i64 steps)
{
    if (jrn_check(journal, steps) != ST_OK) {
        return false;
    }
    int count = (int)steps;
    int first = journal->depth - count;
    Snapshot *snapshot = &journal->items[first];
    reg_restore(registry, snapshot);
    for (int index = first; index < journal->depth; index++) {
        jrn_release_snapshot(&journal->items[index]);
    }
    journal->depth = first;
    return true;
}
