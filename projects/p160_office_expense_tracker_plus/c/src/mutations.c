#include "app.h"

const char *add_expense(Store *store, History *history, const char *id, const char *category,
                        long long amount, int day) {
    if (store_has(store, id)) {
        return "DUP";
    }
    if (store_count(store) >= MAX_EXPENSES) {
        return "FULL";
    }
    Expense expense;
    snprintf(expense.id, sizeof(expense.id), "%s", id);
    snprintf(expense.cat, sizeof(expense.cat), "%s", category);
    expense.amount = amount;
    expense.day = day;
    store_insert(store, &expense);
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "ADD");
    snprintf(record.id, sizeof(record.id), "%s", id);
    history_push(history, &record);
    return NULL;
}

const char *update_expense(Store *store, History *history, const char *id, long long amount,
                           const char *category) {
    Expense *expense = store_get(store, id);
    if (expense == NULL) {
        return "MISSING";
    }
    Expense previous = *expense;
    expense->amount = amount;
    snprintf(expense->cat, sizeof(expense->cat), "%s", category);
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "UPD");
    record.prev = previous;
    history_push(history, &record);
    return NULL;
}

const char *delete_expense(Store *store, History *history, const char *id) {
    Expense *expense = store_get(store, id);
    if (expense == NULL) {
        return "MISSING";
    }
    Expense previous = *expense;
    store_remove(store, id);
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "DEL");
    record.prev = previous;
    history_push(history, &record);
    return NULL;
}

const char *set_budget(Store *store, History *history, const char *category, long long limit) {
    long long previous = 0;
    int had_budget = store_budget_of(store, category, &previous);
    if (!had_budget && store->budget_count >= MAX_BUDGETS) {
        return "FULL";
    }
    store_set_budget(store, category, limit);
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "BUDGET");
    snprintf(record.cat, sizeof(record.cat), "%s", category);
    record.prev_limit = previous;
    record.has_prev_limit = had_budget;
    history_push(history, &record);
    return NULL;
}

int undo_last(Store *store, History *history, char *kind_out) {
    const UndoRecord *peeked = history_peek(history);
    if (peeked == NULL) {
        return 0;
    }
    UndoRecord record = *peeked;
    history_pop(history);
    if (strcmp(record.kind, "ADD") == 0) {
        store_remove(store, record.id);
    } else if (strcmp(record.kind, "UPD") == 0 || strcmp(record.kind, "DEL") == 0) {
        store_insert(store, &record.prev);
    } else if (strcmp(record.kind, "BUDGET") == 0) {
        if (record.has_prev_limit) {
            store_set_budget(store, record.cat, record.prev_limit);
        } else {
            store_drop_budget(store, record.cat);
        }
    }
    snprintf(kind_out, 8, "%s", record.kind);
    return 1;
}
