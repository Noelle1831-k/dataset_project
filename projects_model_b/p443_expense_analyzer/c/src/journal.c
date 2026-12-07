#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

static JournalEntry *next_entry(Journal *journal)
{
    if (journal->count >= MAX_JOURNAL) {
        return NULL;
    }
    memset(&journal->entries[journal->count], 0, sizeof(JournalEntry));
    return &journal->entries[journal->count++];
}

void jrn_record_register(Journal *journal, const char *id)
{
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) {
        return;
    }
    strcpy(entry->kind, "REGISTER");
    strcpy(entry->key, id);
}

void jrn_record_update(Journal *journal, const Expense *previous)
{
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) {
        return;
    }
    strcpy(entry->kind, "UPDATE");
    strcpy(entry->key, previous->id);
    strcpy(entry->category, previous->category);
    entry->amount = previous->amount;
    entry->had_prev = true;
}

void jrn_record_remove(Journal *journal, const Expense *previous)
{
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) {
        return;
    }
    strcpy(entry->kind, "REMOVE");
    strcpy(entry->key, previous->id);
    strcpy(entry->category, previous->category);
    entry->amount = previous->amount;
    entry->had_prev = true;
}

void jrn_record_budget(Journal *journal, const char *category, int64_t old_limit)
{
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) {
        return;
    }
    strcpy(entry->kind, "BUDGET");
    strcpy(entry->key, category);
    entry->had_prev = old_limit >= 0;
    entry->limit = old_limit >= 0 ? old_limit : 0;
}

int jrn_rewind(Journal *journal, Registry *registry, int steps)
{
    int actual = steps < journal->count ? steps : journal->count;
    int remaining = actual;
    while (remaining > 0) {
        JournalEntry entry = journal->entries[--journal->count];
        Expense restored;
        Budget budget;
        if (strcmp(entry.kind, "REGISTER") == 0) {
            reg_remove_expense(registry, entry.key);
        } else if (strcmp(entry.kind, "UPDATE") == 0 ||
                   strcmp(entry.kind, "REMOVE") == 0) {
            if (dom_build_expense(entry.key, entry.category, entry.amount,
                                  &restored) == EC_OK) {
                reg_replace_expense(registry, &restored);
            }
        } else if (strcmp(entry.kind, "BUDGET") == 0) {
            if (entry.had_prev &&
                dom_build_budget(entry.key, entry.limit, &budget) == EC_OK) {
                reg_set_budget(registry, &budget);
            } else {
                reg_clear_budget(registry, entry.key);
            }
        }
        remaining--;
    }
    return actual;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}
