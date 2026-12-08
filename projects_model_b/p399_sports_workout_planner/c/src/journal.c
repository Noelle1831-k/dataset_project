#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

int jrn_record(Journal *journal, const char *action, const char *id,
               int previous_weekly, const char *previous_goal)
{
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return 0;
    }
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    strcpy(entry->action, action);
    strcpy(entry->id, id);
    entry->previous_weekly = previous_weekly;
    strcpy(entry->previous_goal, previous_goal);
    ++journal->count;
    return 1;
}

int jrn_undo(Journal *journal, Registry *reg, char *action_out, char *id_out)
{
    JournalEntry entry;
    Plan *plan;
    if (journal->count == 0) {
        return 0;
    }
    --journal->count;
    entry = journal->entries[journal->count];
    if (strcmp(entry.action, "PLAN") == 0) {
        (void)reg_remove(reg, entry.id);
    } else if (strcmp(entry.action, "LOG") == 0) {
        plan = reg_find(reg, entry.id);
        if (plan == NULL || plan->session_count == 0) {
            return 0;
        }
        --plan->session_count;
    } else if (strcmp(entry.action, "ADJUST") == 0) {
        plan = reg_find(reg, entry.id);
        if (plan == NULL) {
            return 0;
        }
        plan->weekly = entry.previous_weekly;
        strcpy(plan->goal, entry.previous_goal);
    }
    strcpy(action_out, entry.action);
    strcpy(id_out, entry.id);
    return 1;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

int jrn_empty(const Journal *journal)
{
    return journal->count == 0;
}
