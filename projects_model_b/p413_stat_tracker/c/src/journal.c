#include "common.h"

void jrn_init(Journal *journal)
{
    journal->count = 0;
}

int jrn_record(Journal *journal, const char *command, const Registry *reg)
{
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return 0;
    }
    entry = &journal->entries[journal->count];
    entry->seq = journal->count + 1;
    memset(entry->command, 0, sizeof(entry->command));
    strncpy(entry->command, command, sizeof(entry->command) - 1);
    reg_snapshot(reg, &entry->before);
    journal->count += 1;
    return entry->seq;
}

int jrn_size(const Journal *journal)
{
    return journal->count;
}

bool jrn_rollback(Journal *journal, int steps, Registry *reg,
                  int *seq, int *players)
{
    int start;
    JournalEntry *target;
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    start = journal->count - steps;
    target = &journal->entries[start];
    reg_restore(reg, &target->before);
    *seq = target->seq;
    *players = reg_count(reg);
    journal->count = start;
    return true;
}
