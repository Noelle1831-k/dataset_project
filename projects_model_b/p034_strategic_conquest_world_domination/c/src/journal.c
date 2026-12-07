#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof *journal);
}

void jrn_push(Journal *journal, const char *label, const GameState *state)
{
    if (journal->count == MAX_JOURNAL) {
        memmove(&journal->items[0], &journal->items[1],
                sizeof(Snapshot) * (MAX_JOURNAL - 1));
        journal->count = MAX_JOURNAL - 1;
    }
    snprintf(journal->items[journal->count].label,
             sizeof journal->items[journal->count].label, "%s", label);
    journal->items[journal->count].state = *state;
    ++journal->count;
}

bool jrn_rollback(Journal *journal, int64_t steps, GameState *out)
{
    int index;
    if (steps < 1 || steps > (int64_t)journal->count) return false;
    index = journal->count - (int)steps;
    *out = journal->items[index].state;
    journal->count = index;
    return true;
}
