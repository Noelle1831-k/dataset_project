#include "common.h"

StatusCode jrn_init(Journal *journal, int capacity)
{
    journal->slots = (Snapshot *)calloc((size_t)capacity, sizeof(Snapshot));
    if (journal->slots == NULL) {
        journal->capacity = 0;
        journal->head = 0;
        journal->count = 0;
        journal->replays = 0;
        return ST_EMPTY;
    }
    journal->capacity = capacity;
    journal->head = 0;
    journal->count = 0;
    journal->replays = 0;
    return ST_OK;
}

void jrn_free(Journal *journal)
{
    free(journal->slots);
    journal->slots = NULL;
    journal->capacity = 0;
    journal->head = 0;
    journal->count = 0;
}

void jrn_record(Journal *journal, const Snapshot *snap)
{
    int index;
    if (journal->capacity <= 0) {
        return;
    }
    if (journal->count == journal->capacity) {
        journal->head = (journal->head + 1) % journal->capacity;
        journal->count -= 1;
    }
    index = (journal->head + journal->count) % journal->capacity;
    journal->slots[index] = *snap;
    journal->count += 1;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

StatusCode jrn_replay(Journal *journal, Registry *registry, int64_t steps)
{
    int64_t remaining = steps;
    if (steps < 1 || steps > (int64_t)journal->count) {
        return ST_EMPTY;
    }
    while (remaining > 0) {
        int index = (journal->head + journal->count - 1) % journal->capacity;
        reg_restore(registry, &journal->slots[index]);
        journal->count -= 1;
        journal->replays += 1;
        remaining -= 1;
    }
    return ST_OK;
}
