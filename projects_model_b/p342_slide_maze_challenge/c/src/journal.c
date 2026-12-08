#include "common.h"

void jrn_init(Journal *journal)
{
    journal->count = 0;
}

void jrn_reset(Journal *journal)
{
    journal->count = 0;
}

void jrn_record(Journal *journal, const RunState *run)
{
    if (journal->count >= JRN_CAPACITY) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(Snapshot) * (size_t)(JRN_CAPACITY - 1));
        journal->count = JRN_CAPACITY - 1;
    }
    dom_capture(run, &journal->entries[journal->count]);
    journal->count += 1;
}

int jrn_size(const Journal *journal)
{
    return journal->count;
}

int jrn_undo(Journal *journal, RunState *run, int requested)
{
    int actual = requested < journal->count ? requested : journal->count;
    Snapshot target;
    if (actual <= 0) {
        return 0;
    }
    target = journal->entries[journal->count - actual];
    journal->count -= actual;
    dom_restore(run, &target);
    return actual;
}
