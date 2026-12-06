#include "app.hpp"

std::string add_expense(Store &store, History &history, const std::string &id,
                        const std::string &category, long long amount, int day) {
    if (store_has(store, id)) {
        return "DUP";
    }
    if (store_count(store) >= 1000) {
        return "FULL";
    }
    Expense expense;
    expense.id = id;
    expense.cat = category;
    expense.amount = amount;
    expense.day = day;
    store_insert(store, expense);
    UndoRecord record{};
    record.kind = "ADD";
    record.id = id;
    history_push(history, record);
    return "";
}

std::string update_expense(Store &store, History &history, const std::string &id,
                           long long amount, const std::string &category) {
    const Expense *found = store_get(store, id);
    if (found == nullptr) {
        return "MISSING";
    }
    Expense previous = *found;
    store.expenses[id].amount = amount;
    store.expenses[id].cat = category;
    UndoRecord record{};
    record.kind = "UPD";
    record.has_prev = true;
    record.prev = previous;
    history_push(history, record);
    return "";
}

std::string delete_expense(Store &store, History &history, const std::string &id) {
    const Expense *found = store_get(store, id);
    if (found == nullptr) {
        return "MISSING";
    }
    Expense previous = *found;
    store_remove(store, id);
    UndoRecord record{};
    record.kind = "DEL";
    record.has_prev = true;
    record.prev = previous;
    history_push(history, record);
    return "";
}

std::string set_budget(Store &store, History &history, const std::string &category, long long limit) {
    long long previous = 0;
    bool had_budget = store_budget_of(store, category, previous);
    if (!had_budget && static_cast<long long>(store.budgets.size()) >= 64) {
        return "FULL";
    }
    store_set_budget(store, category, limit);
    UndoRecord record{};
    record.kind = "BUDGET";
    record.cat = category;
    record.has_prev_limit = had_budget;
    record.prev_limit = previous;
    history_push(history, record);
    return "";
}

std::string undo_last(Store &store, History &history) {
    const UndoRecord *peeked = history_peek(history);
    if (peeked == nullptr) {
        return "";
    }
    UndoRecord record = *peeked;
    history_pop(history);
    if (record.kind == "ADD") {
        store_remove(store, record.id);
    } else if (record.kind == "UPD" || record.kind == "DEL") {
        store_insert(store, record.prev);
    } else if (record.kind == "BUDGET") {
        if (record.has_prev_limit) {
            store_set_budget(store, record.cat, record.prev_limit);
        } else {
            store_drop_budget(store, record.cat);
        }
    }
    return record.kind;
}
