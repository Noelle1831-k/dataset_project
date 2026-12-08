#include "common.h"

bool jrn_record(Journal *journal, const Registry *repo)
{
    if (journal->count >= JOURNAL_LIMIT) {
        memmove(&journal->states[0], &journal->states[1],
                sizeof(Registry) * (size_t)(JOURNAL_LIMIT - 1));
        journal->count = JOURNAL_LIMIT - 1;
    }
    reg_snapshot(repo, &journal->states[journal->count]);
    journal->count += 1;
    return true;
}

void jrn_discard_last(Journal *journal)
{
    if (journal->count > 0) { journal->count -= 1; }
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

bool jrn_undo(Journal *journal, Registry *repo, int steps)
{
    Registry state;
    int index;
    if (steps < 1 || journal->count < steps) { return false; }
    for (index = 0; index < steps; ++index) {
        state = journal->states[journal->count - 1];
        journal->count -= 1;
    }
    reg_restore(repo, &state);
    return true;
}
