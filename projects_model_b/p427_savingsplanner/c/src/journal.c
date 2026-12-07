#include "common.h"

Journal *jrn_create(int capacity)
{
    if (capacity < 1) {
        return NULL;
    }
    Journal *journal = (Journal *)calloc((size_t)1, sizeof(Journal));
    if (journal == NULL) {
        return NULL;
    }
    journal->slots = (Registry *)calloc((size_t)capacity, sizeof(Registry));
    if (journal->slots == NULL) {
        free(journal);
        return NULL;
    }
    journal->capacity = capacity;
    journal->count = 0;
    journal->start = 0;
    return journal;
}

void jrn_free(Journal *journal)
{
    if (journal == NULL) {
        return;
    }
    free(journal->slots);
    free(journal);
}

int jrn_depth(const Journal *journal)
{
    if (journal == NULL) {
        return 0;
    }
    return journal->count;
}

StatusCode jrn_capture(Journal *journal, const Registry *reg)
{
    if (journal == NULL || journal->slots == NULL) {
        return ST_RANGE;
    }
    int index;
    if (journal->count == journal->capacity) {
        index = journal->start;
        journal->start = (journal->start + 1) % journal->capacity;
    } else {
        index = (journal->start + journal->count) % journal->capacity;
        journal->count += 1;
    }
    journal->slots[index] = *reg;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
                        int64_t *restored)
{
    if (steps < 1) {
        return ST_RANGE;
    }
    if (journal == NULL || steps > (int64_t)journal->count) {
        return ST_NO_HISTORY;
    }
    int logical = journal->count - (int)steps;
    int physical = (journal->start + logical) % journal->capacity;
    *reg = journal->slots[physical];
    journal->count = logical;
    *restored = steps;
    return ST_OK;
}
