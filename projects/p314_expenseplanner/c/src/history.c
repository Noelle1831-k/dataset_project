#include "app.h"

static bool history_ready(const History *log) {
    return log->count < EP_MAX_HISTORY;
}

void history_record_add(History *log, const Expense *expense) {
    if (!history_ready(log)) {
        return;
    }
    HistoryEntry *entry = &log->entries[log->count];
    memset(entry, 0, sizeof(*entry));
    entry->action = EP_ACTION_ADD;
    entry->expense = *expense;
    log->count += 1;
}

void history_record_update(History *log, const Expense *expense) {
    if (!history_ready(log)) {
        return;
    }
    HistoryEntry *entry = &log->entries[log->count];
    memset(entry, 0, sizeof(*entry));
    entry->action = EP_ACTION_UPDATE;
    entry->expense = *expense;
    log->count += 1;
}

void history_record_delete(History *log, const Expense *expense) {
    if (!history_ready(log)) {
        return;
    }
    HistoryEntry *entry = &log->entries[log->count];
    memset(entry, 0, sizeof(*entry));
    entry->action = EP_ACTION_DELETE;
    entry->expense = *expense;
    log->count += 1;
}

void history_record_budget(History *log, const char *category,
                          long long old_limit, bool had_budget) {
    if (!history_ready(log)) {
        return;
    }
    HistoryEntry *entry = &log->entries[log->count];
    memset(entry, 0, sizeof(*entry));
    entry->action = EP_ACTION_BUDGET;
    strcpy(entry->category, category);
    entry->old_limit = old_limit;
    entry->had_budget = had_budget;
    log->count += 1;
}

const char *history_action_name(int action) {
    if (action == EP_ACTION_ADD) {
        return "ADD";
    }
    if (action == EP_ACTION_UPDATE) {
        return "UPDATE";
    }
    if (action == EP_ACTION_DELETE) {
        return "DELETE";
    }
    return "BUDGET";
}

void history_undo(Store *store, History *log) {
    if (log->count <= 0) {
        emit_error(EP_ERR_HISTORY_EMPTY);
        return;
    }
    log->count -= 1;
    HistoryEntry entry = log->entries[log->count];
    if (entry.action == EP_ACTION_ADD) {
        store_remove(store, entry.expense.id);
        printf("OK UNDO ADD %d\n", entry.expense.id);
    } else if (entry.action == EP_ACTION_UPDATE) {
        store_replace(store, &entry.expense);
        printf("OK UNDO UPDATE %d\n", entry.expense.id);
    } else if (entry.action == EP_ACTION_DELETE) {
        store_add(store, &entry.expense);
        printf("OK UNDO DELETE %d\n", entry.expense.id);
    } else {
        if (entry.had_budget) {
            store_set_budget(store, entry.category, entry.old_limit);
        } else {
            store_remove_budget(store, entry.category);
        }
        printf("OK UNDO BUDGET %s\n", entry.category);
    }
}
