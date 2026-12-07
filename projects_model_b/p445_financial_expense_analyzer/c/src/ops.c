#include "common.h"

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_register(OperationEngine *engine, const char *ident,
                        const char *category, int64_t amount, int day,
                        CommandResult *result, const char **error) {
    if (reg_find(&engine->registry, ident) >= 0) {
        *error = "ERR DUPLICATE";
        return ST_BAD_ARG;
    }
    Expense expense;
    snprintf(expense.ident, sizeof(expense.ident), "%s", ident);
    snprintf(expense.category, sizeof(expense.category), "%s", category);
    expense.amount = amount;
    expense.day = day;
    if (!dom_expense_valid(&expense)) {
        *error = "ERR BAD_AMOUNT";
        return ST_BAD_ARG;
    }
    if (reg_add(&engine->registry, &expense) != ST_OK) {
        *error = "ERR CAPACITY";
        return ST_BAD_ARG;
    }
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    snprintf(snapshot.action, sizeof(snapshot.action), "REGISTER");
    snprintf(snapshot.ident, sizeof(snapshot.ident), "%s", ident);
    jrn_record(&engine->journal, &snapshot);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK REGISTER %s", ident);
    resp_push(result, line);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *ident, int64_t amount,
                      int day, CommandResult *result, const char **error) {
    int index = reg_find(&engine->registry, ident);
    if (index < 0) {
        *error = "ERR NOT_FOUND";
        return ST_NOT_FOUND;
    }
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    snprintf(snapshot.action, sizeof(snapshot.action), "UPDATE");
    snprintf(snapshot.ident, sizeof(snapshot.ident), "%s", ident);
    snapshot.amount = engine->registry.items[index].amount;
    snapshot.day = engine->registry.items[index].day;
    jrn_record(&engine->journal, &snapshot);
    reg_update(&engine->registry, ident, amount, day);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK UPDATE %s", ident);
    resp_push(result, line);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const char *ident,
                      CommandResult *result, const char **error) {
    Expense removed;
    if (reg_remove(&engine->registry, ident, &removed) != ST_OK) {
        *error = "ERR NOT_FOUND";
        return ST_NOT_FOUND;
    }
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    snprintf(snapshot.action, sizeof(snapshot.action), "REMOVE");
    snprintf(snapshot.ident, sizeof(snapshot.ident), "%s", removed.ident);
    snprintf(snapshot.category, sizeof(snapshot.category), "%s", removed.category);
    snapshot.amount = removed.amount;
    snapshot.day = removed.day;
    jrn_record(&engine->journal, &snapshot);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK REMOVE %s", ident);
    resp_push(result, line);
    return ST_OK;
}

StatusCode ops_budget(OperationEngine *engine, const char *category,
                      int64_t limit_cents, CommandResult *result, const char **error) {
    (void)error;
    int64_t old_limit = 0;
    bool had_budget = reg_budget(&engine->registry, category, &old_limit);
    Snapshot snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    snprintf(snapshot.action, sizeof(snapshot.action), "BUDGET");
    snprintf(snapshot.category, sizeof(snapshot.category), "%s", category);
    snapshot.had_budget = had_budget;
    snapshot.limit_cents = had_budget ? old_limit : 0;
    jrn_record(&engine->journal, &snapshot);
    reg_set_budget(&engine->registry, category, limit_cents);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK BUDGET %s %" PRId64, category, limit_cents);
    resp_push(result, line);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, int64_t steps,
                        CommandResult *result, const char **error) {
    if (steps > (int64_t)jrn_size(&engine->journal)) {
        *error = "ERR NO_HISTORY";
        return ST_BAD_ARG;
    }
    int64_t applied = jrn_rollback(&engine->journal, &engine->registry, steps);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK ROLLBACK %" PRId64 " %d", applied,
             jrn_size(&engine->journal));
    resp_push(result, line);
    return ST_OK;
}

BudgetAlert ops_alert(const Registry *registry, const char *category) {
    BudgetAlert alert;
    memset(&alert, 0, sizeof(alert));
    snprintf(alert.category, sizeof(alert.category), "%s", category);
    alert.spent = reg_category_total(registry, category);
    alert.budgeted = reg_budget(registry, category, &alert.limit_cents);
    if (!alert.budgeted) {
        alert.limit_cents = 0;
    }
    dom_classify(alert.spent, alert.budgeted, alert.limit_cents, alert.status,
                 &alert.used_bps);
    if (alert.budgeted && alert.spent > alert.limit_cents) {
        alert.over = alert.spent - alert.limit_cents;
    }
    return alert;
}
