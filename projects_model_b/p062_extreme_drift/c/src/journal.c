#include "common.h"

void jrn_init(JournalLog *journal)
{
    memset(journal, 0, sizeof(*journal));
    journal->head = 0;
    journal->size = 0;
    journal->capacity = MAX_HISTORY;
}

void jrn_record(JournalLog *journal, const char *kind, const Snapshot *pre)
{
    int slot = 0;
    if (journal->size < journal->capacity) {
        slot = (journal->head + journal->size) % journal->capacity;
        journal->size++;
    } else {
        slot = journal->head;
        journal->head = (journal->head + 1) % journal->capacity;
    }
    memset(&journal->entries[slot], 0, sizeof(journal->entries[slot]));
    snprintf(journal->entries[slot].kind, sizeof(journal->entries[slot].kind), "%s", kind);
    journal->entries[slot].pre_state = *pre;
}

int jrn_depth(const JournalLog *journal)
{
    return journal->size;
}

const char *jrn_last_kind(const JournalLog *journal)
{
    int slot = 0;
    if (journal->size == 0) {
        return "NONE";
    }
    slot = (journal->head + journal->size - 1) % journal->capacity;
    return journal->entries[slot].kind;
}

StatusCode jrn_rollback(JournalLog *journal, int64_t steps, int *actual, Snapshot *out)
{
    int taken = 0;
    int slot = 0;
    if (journal->size == 0) {
        return ST_EMPTY;
    }
    if (steps > journal->size) {
        taken = journal->size;
    } else {
        taken = (int)steps;
    }
    for (int index = 0; index < taken; index++) {
        slot = (journal->head + journal->size - 1) % journal->capacity;
        *out = journal->entries[slot].pre_state;
        journal->size--;
    }
    *actual = taken;
    return ST_OK;
}
