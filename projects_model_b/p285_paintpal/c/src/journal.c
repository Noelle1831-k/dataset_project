#include "common.h"

static bool journal_reserve(Journal *journal, int wanted)
{
    int capacity;
    Snapshot *grown;

    if (wanted <= journal->capacity) {
        return true;
    }
    capacity = journal->capacity > 0 ? journal->capacity : 8;
    while (capacity < wanted) {
        capacity *= 2;
    }
    grown = (Snapshot *)realloc(journal->frames,
                                (size_t)capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    journal->frames = grown;
    journal->capacity = capacity;
    return true;
}

void jrn_init(Journal *journal)
{
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal)
{
    int index;

    for (index = 0; index < journal->count; index++) {
        reg_free_snapshot(&journal->frames[index]);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

bool jrn_capture(Journal *journal, Registry *registry)
{
    if (!journal_reserve(journal, journal->count + 1)) {
        return false;
    }
    reg_snapshot(registry, &journal->frames[journal->count]);
    journal->count++;
    return true;
}

long long jrn_rollback(Journal *journal, Registry *registry, long long steps)
{
    long long available = (long long)journal->count;
    long long effective = steps < available ? steps : available;
    int target;
    int index;

    if (effective <= 0) {
        return 0;
    }
    target = (int)(available - effective);
    if (!reg_restore(registry, &journal->frames[target])) {
        return 0;
    }
    for (index = target; index < journal->count; index++) {
        reg_free_snapshot(&journal->frames[index]);
    }
    journal->count = target;
    return effective;
}
