#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    free(journal->items);
    memset(journal, 0, sizeof(*journal));
}

static bool reserve_journal(Journal *journal, size_t need) {
    if (journal->capacity >= need) {
        return true;
    }
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity;
    while (capacity < need) {
        capacity *= 2;
    }
    JournalEntry *items = realloc(journal->items, capacity * sizeof(JournalEntry));
    if (items == NULL) {
        return false;
    }
    journal->items = items;
    journal->capacity = capacity;
    return true;
}

static JournalEntry *append_entry(Journal *journal) {
    if (!reserve_journal(journal, journal->count + 1)) {
        return NULL;
    }
    JournalEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    journal->count += 1;
    return entry;
}

bool jrn_record_budget(Journal *journal, const char *period, bool had_value,
                       int64_t previous) {
    JournalEntry *entry = append_entry(journal);
    if (entry == NULL) {
        return false;
    }
    entry->kind = JRN_BUDGET;
    snprintf(entry->period, sizeof(entry->period), "%s", period);
    entry->had_value = had_value;
    entry->previous = previous;
    return true;
}

bool jrn_record_add(Journal *journal, const Expense *expense) {
    JournalEntry *entry = append_entry(journal);
    if (entry == NULL) {
        return false;
    }
    entry->kind = JRN_ADD;
    entry->expense = *expense;
    return true;
}

bool jrn_record_update(Journal *journal, const Expense *expense) {
    JournalEntry *entry = append_entry(journal);
    if (entry == NULL) {
        return false;
    }
    entry->kind = JRN_UPDATE;
    entry->expense = *expense;
    return true;
}

bool jrn_record_remove(Journal *journal, const Expense *expense) {
    JournalEntry *entry = append_entry(journal);
    if (entry == NULL) {
        return false;
    }
    entry->kind = JRN_REMOVE;
    entry->expense = *expense;
    return true;
}

int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                     Output *output) {
    int64_t actual = 0;
    char line[OUT_LINE_MAX];
    while (journal->count > 0 && actual < steps) {
        JournalEntry entry = journal->items[journal->count - 1];
        journal->count -= 1;
        if (entry.kind == JRN_BUDGET) {
            if (entry.had_value) {
                reg_set_budget(registry, entry.period, entry.previous);
            } else {
                reg_clear_budget(registry, entry.period);
            }
            snprintf(line, sizeof(line), "UNDO BUDGET %s", entry.period);
        } else if (entry.kind == JRN_ADD) {
            reg_drop(registry, entry.expense.ident);
            snprintf(line, sizeof(line), "UNDO ADD %" PRId64, entry.expense.ident);
        } else if (entry.kind == JRN_UPDATE) {
            reg_put(registry, &entry.expense);
            snprintf(line, sizeof(line), "UNDO UPDATE %" PRId64, entry.expense.ident);
        } else {
            reg_put(registry, &entry.expense);
            snprintf(line, sizeof(line), "UNDO REMOVE %" PRId64, entry.expense.ident);
        }
        out_add(output, line);
        actual += 1;
    }
    snprintf(line, sizeof(line), "OK ROLLBACK %" PRId64, actual);
    out_add(output, line);
    return actual;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}
