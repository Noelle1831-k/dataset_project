#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(Journal));
    journal->n = 0;
    journal->total_captures = 0;
}

void jrn_capture(Journal *journal, const Registry *reg)
{
    if (journal->n >= JOURNAL_LIMIT) {
        free(journal->entries[0].items);
        for (int index = 1; index < journal->n; index++) {
            journal->entries[index - 1] = journal->entries[index];
        }
        journal->n -= 1;
    }
    Snapshot *slot = &journal->entries[journal->n];
    reg_snapshot(reg, slot);
    journal->n += 1;
    journal->total_captures += 1;
}

int jrn_depth(const Journal *journal)
{
    return journal->n;
}

int64_t jrn_rollback(Journal *journal, int64_t steps, Registry *reg)
{
    int64_t undone = 0;
    while (undone < steps && journal->n > 0) {
        journal->n -= 1;
        Snapshot *slot = &journal->entries[journal->n];
        reg_restore(reg, slot);
        free(slot->items);
        slot->items = NULL;
        slot->count = 0;
        undone += 1;
    }
    return undone;
}

void jrn_clear(Journal *journal)
{
    for (int index = 0; index < journal->n; index++) {
        free(journal->entries[index].items);
        journal->entries[index].items = NULL;
        journal->entries[index].count = 0;
    }
    journal->n = 0;
}
