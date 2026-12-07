#include "common.h"

void jrn_clear(Journal *journal)
{
    journal->size = 0;
    memset(journal->history, 0, sizeof(journal->history));
}

void jrn_record(Journal *journal, const Race *race, const Registry *reg)
{
    Snapshot *slot;
    if (journal->size >= MAX_HISTORY) {
        memmove(&journal->history[0], &journal->history[1],
                sizeof(Snapshot) * (size_t)(MAX_HISTORY - 1));
        journal->size = MAX_HISTORY - 1;
    }
    slot = &journal->history[journal->size];
    slot->race = *race;
    reg_snapshot(reg, slot->cars, &slot->car_count);
    journal->size++;
}

int jrn_size(const Journal *journal)
{
    return journal->size;
}

bool jrn_undo(Journal *journal, int64_t steps, Race *race, Registry *reg)
{
    int start;
    Snapshot snapshot;
    if (steps < 1 || steps > (int64_t)journal->size) {
        return false;
    }
    start = journal->size - (int)steps;
    snapshot = journal->history[start];
    journal->size = start;
    reg_restore(reg, snapshot.cars, snapshot.car_count);
    *race = snapshot.race;
    return true;
}
