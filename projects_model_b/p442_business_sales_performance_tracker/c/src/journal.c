#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

static JournalEntry *next_entry(Journal *journal) {
    JournalEntry *entry;
    if (journal->count >= JOURNAL_MAX) return NULL;
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    journal->count += 1;
    return entry;
}

void jrn_add(Journal *journal, const Sale *sale) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->kind = J_ADD;
    strcpy(entry->id, sale->id);
}

void jrn_update(Journal *journal, const Sale *sale) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->kind = J_UPDATE;
    strcpy(entry->id, sale->id);
    entry->old_amount = sale->amount;
}

void jrn_close(Journal *journal, const Sale *sale) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->kind = J_CLOSE;
    strcpy(entry->id, sale->id);
}

void jrn_remove(Journal *journal, const Sale *sale) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->kind = J_REMOVE;
    entry->removed = *sale;
    strcpy(entry->id, sale->id);
}

void jrn_goal(Journal *journal, const char *rep, int had_goal, int64_t old_goal) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->kind = J_GOAL;
    strcpy(entry->rep, rep);
    entry->had_goal = had_goal;
    entry->old_goal = old_goal;
}

StatusCode jrn_rollback(Registry *reg, Journal *journal, size_t steps, size_t *remaining) {
    size_t index;
    if (steps == 0 || steps > journal->count) return ST_BAD_ARG;
    for (index = 0; index < steps; index += 1) {
        JournalEntry entry = journal->entries[journal->count - 1];
        Sale *sale;
        journal->count -= 1;
        if (entry.kind == J_ADD) {
            reg_remove(reg, entry.id, NULL);
        } else if (entry.kind == J_UPDATE) {
            sale = reg_find(reg, entry.id);
            if (sale != NULL) sale->amount = entry.old_amount;
        } else if (entry.kind == J_CLOSE) {
            sale = reg_find(reg, entry.id);
            if (sale != NULL) sale->closed = 0;
        } else if (entry.kind == J_REMOVE) {
            reg_add(reg, &entry.removed);
        } else if (entry.kind == J_GOAL) {
            if (entry.had_goal) reg_set_goal(reg, entry.rep, entry.old_goal);
            else reg_remove_goal(reg, entry.rep);
        }
    }
    *remaining = journal->count;
    return ST_OK;
}
