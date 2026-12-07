#include "common.h"

static void add_alert(Registry *registry, const char *category, Response *out)
{
    int64_t excess = dom_overrun(reg_spend_for(registry, category),
                                 reg_budget_limit(registry, category));
    if (excess > 0) {
        resp_format(out, "ALERT category=%s over=%" PRId64, category, excess);
    }
}

void ops_register(Registry *registry, Journal *journal, const char *id,
                  const char *category, int64_t amount, Response *out)
{
    Expense expense;
    if (reg_has_expense(registry, id)) {
        resp_err(out, EC_EXISTS);
        return;
    }
    if (dom_build_expense(id, category, amount, &expense) != EC_OK ||
        reg_add_expense(registry, &expense) != ST_OK) {
        resp_err(out, EC_BAD_ARG);
        return;
    }
    jrn_record_register(journal, id);
    resp_format(out, "OK REGISTER id=%s count=%d", id, reg_expense_count(registry));
    add_alert(registry, category, out);
}

void ops_update(Registry *registry, Journal *journal, const char *id,
                const char *category, int64_t amount, Response *out)
{
    const Expense *found = reg_get_expense(registry, id);
    Expense previous;
    Expense replacement;
    if (found == NULL) {
        resp_err(out, EC_NOT_FOUND);
        return;
    }
    previous = *found;
    if (dom_build_expense(id, category, amount, &replacement) != EC_OK) {
        resp_err(out, EC_BAD_ARG);
        return;
    }
    jrn_record_update(journal, &previous);
    reg_replace_expense(registry, &replacement);
    resp_format(out, "OK UPDATE id=%s count=%d", id, reg_expense_count(registry));
    add_alert(registry, category, out);
}

void ops_remove(Registry *registry, Journal *journal, const char *id, Response *out)
{
    const Expense *found = reg_get_expense(registry, id);
    Expense previous;
    if (found == NULL) {
        resp_err(out, EC_NOT_FOUND);
        return;
    }
    previous = *found;
    jrn_record_remove(journal, &previous);
    reg_remove_expense(registry, id);
    resp_format(out, "OK REMOVE id=%s count=%d", id, reg_expense_count(registry));
}

void ops_budget(Registry *registry, Journal *journal, const char *category,
                int64_t limit, Response *out)
{
    Budget budget;
    int64_t old_limit = reg_budget_limit(registry, category);
    if (dom_build_budget(category, limit, &budget) != EC_OK ||
        reg_set_budget(registry, &budget) != ST_OK) {
        resp_err(out, EC_BAD_ARG);
        return;
    }
    jrn_record_budget(journal, category, old_limit);
    resp_format(out, "OK BUDGET category=%s limit=%" PRId64, category, limit);
    add_alert(registry, category, out);
}

void ops_rollback(Registry *registry, Journal *journal, int steps, Response *out)
{
    int actual = jrn_rewind(journal, registry, steps);
    resp_format(out, "OK ROLLBACK steps=%d count=%d", actual,
                reg_expense_count(registry));
}

void ops_report(Registry *registry, const char *category, Response *out)
{
    CategoryRow rows[MAX_CATEGORIES];
    int64_t amounts[MAX_EXPENSES];
    int row_count;
    int value_count;
    if (category != NULL && !reg_has_category(registry, category)) {
        resp_err(out, EC_NOT_FOUND);
        return;
    }
    row_count = srch_build_rows(registry, category, rows, MAX_CATEGORIES);
    value_count = srch_derive_amounts(registry, category, amounts, MAX_EXPENSES);
    met_format_report(out, rows, row_count);
    met_summary(out, rows, row_count);
    met_stats(out, amounts, value_count);
}

void ops_leaderboard(Registry *registry, int width, const char *category,
                     Response *out)
{
    Expense selected[MAX_EXPENSES];
    int count = srch_collect_leaderboard(registry, width, category, selected,
                                         MAX_EXPENSES);
    met_leaderboard(out, selected, count, reg_total_spend(registry));
}
