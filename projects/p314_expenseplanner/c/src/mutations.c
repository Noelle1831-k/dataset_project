#include "app.h"

static Expense make_expense(const Command *command) {
    Expense expense;
    expense.id = command->id;
    strcpy(expense.category, command->category);
    expense.amount = command->amount;
    expense.day = command->day;
    return expense;
}

void cmd_add(Store *store, const Command *command, History *log) {
    if (store_find(store, command->id) >= 0) {
        emit_error(EP_ERR_DUP_ID);
        return;
    }
    if (store->expense_count >= EP_MAX_ITEMS) {
        emit_error(EP_ERR_RANGE);
        return;
    }
    Expense expense = make_expense(command);
    history_record_add(log, &expense);
    store_add(store, &expense);
    printf("OK ADD %d\n", command->id);
}

void cmd_update(Store *store, const Command *command, History *log) {
    int index = store_find(store, command->id);
    if (index < 0) {
        emit_error(EP_ERR_NOT_FOUND);
        return;
    }
    history_record_update(log, &store->expenses[index]);
    Expense replacement = make_expense(command);
    store_replace(store, &replacement);
    printf("OK UPDATE %d\n", command->id);
}

void cmd_delete(Store *store, const Command *command, History *log) {
    int index = store_find(store, command->id);
    if (index < 0) {
        emit_error(EP_ERR_NOT_FOUND);
        return;
    }
    history_record_delete(log, &store->expenses[index]);
    store_remove(store, command->id);
    printf("OK DELETE %d\n", command->id);
}

void cmd_budget(Store *store, const Command *command, History *log) {
    long long old_limit = store_get_budget(store, command->category);
    bool had_budget = store_has_budget(store, command->category);
    if (!had_budget && store->budget_count >= EP_MAX_BUDGETS) {
        emit_error(EP_ERR_RANGE);
        return;
    }
    history_record_budget(log, command->category, old_limit, had_budget);
    store_set_budget(store, command->category, command->limit);
    printf("OK BUDGET %s %lld\n", command->category, command->limit);
}
