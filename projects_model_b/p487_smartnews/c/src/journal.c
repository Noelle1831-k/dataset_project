#include "common.h"

bool jrn_init(JournalLog *journal, size_t capacity)
{
    journal->snaps = NULL;
    journal->capacity = 0U;
    journal->start = 0U;
    journal->size = 0U;
    if (capacity == 0U) {
        return false;
    }
    journal->snaps = (Registry *)calloc(capacity, sizeof(Registry));
    if (journal->snaps == NULL) {
        return false;
    }
    journal->capacity = capacity;
    return true;
}

void jrn_destroy(JournalLog *journal)
{
    free(journal->snaps);
    journal->snaps = NULL;
    journal->capacity = 0U;
    journal->start = 0U;
    journal->size = 0U;
}

void jrn_capture(JournalLog *journal, const Registry *registry)
{
    if (journal->snaps == NULL || journal->capacity == 0U) {
        return;
    }
    size_t slot;
    if (journal->size == journal->capacity) {
        slot = journal->start;
        journal->start = (journal->start + 1U) % journal->capacity;
    } else {
        slot = (journal->start + journal->size) % journal->capacity;
        journal->size++;
    }
    journal->snaps[slot] = *registry;
}

size_t jrn_size(const JournalLog *journal)
{
    return journal->size;
}

StatusCode jrn_rollback(JournalLog *journal, int amount, Registry *state,
                        int *restored)
{
    if (journal->size == 0U) {
        return ST_EMPTY;
    }
    int wanted = amount;
    if ((size_t)wanted > journal->size) {
        wanted = (int)journal->size;
    }
    for (int step = 0; step < wanted; step++) {
        size_t slot = (journal->start + journal->size - 1U) % journal->capacity;
        *state = journal->snaps[slot];
        journal->size--;
    }
    *restored = wanted;
    return ST_OK;
}
