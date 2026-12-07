#include "common.h"

void jrn_init(JournalLog *journal)
{
    memset(journal, 0, sizeof(*journal));
}

void jrn_clear(JournalLog *journal)
{
    journal->depth = 0;
}

void jrn_record(JournalLog *journal, const char *label, const Snapshot *state)
{
    int slot;
    (void)label;
    if (journal->depth >= MAX_HISTORY) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(Snapshot) * (MAX_HISTORY - 1));
        journal->depth = MAX_HISTORY - 1;
    }
    slot = journal->depth;
    journal->entries[slot] = *state;
    journal->depth++;
}

int jrn_depth(const JournalLog *journal)
{
    return journal->depth;
}

bool jrn_rewind(JournalLog *journal, int steps, Snapshot *out)
{
    int index;
    if (steps < 1 || steps > journal->depth) {
        return false;
    }
    index = journal->depth - steps;
    *out = journal->entries[index];
    journal->depth = index;
    return true;
}
