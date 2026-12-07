#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void met_summary(const Registry *registry, CommandResult *result) {
    CategoryName names[MAX_CATEGORIES];
    int name_count = reg_names(registry, names, MAX_CATEGORIES);
    int64_t spent_total = 0;
    int64_t budget_total = 0;
    char line[OUT_LINE_MAX];
    for (int i = 0; i < name_count; ++i) {
        BudgetAlert alert = ops_alert(registry, names[i].name);
        spent_total += alert.spent;
        char budget_text[32];
        if (alert.budgeted) {
            budget_total += alert.limit_cents;
            snprintf(budget_text, sizeof(budget_text), "%" PRId64, alert.limit_cents);
        } else {
            snprintf(budget_text, sizeof(budget_text), "none");
        }
        snprintf(line, sizeof(line),
                 "CATEGORY %s spent=%" PRId64 " budget=%s used_bps=%" PRId64
                 " status=%s",
                 names[i].name, alert.spent, budget_text, alert.used_bps, alert.status);
        resp_push(result, line);
    }
    snprintf(line, sizeof(line),
             "TOTAL spent=%" PRId64 " budget=%" PRId64 " remaining=%" PRId64
             " entries=%d categories=%d",
             spent_total, budget_total, budget_total - spent_total,
             reg_size(registry), name_count);
    resp_push(result, line);
    for (int i = 0; i < name_count; ++i) {
        BudgetAlert alert = ops_alert(registry, names[i].name);
        if (strcmp(alert.status, "OVER") == 0) {
            snprintf(line, sizeof(line), "ALERT %s over=%" PRId64,
                     names[i].name, alert.over);
            resp_push(result, line);
            snprintf(line, sizeof(line), "TIP %s trim=%" PRId64,
                     names[i].name, alert.over);
            resp_push(result, line);
        }
    }
    CategoryRank ranks[MAX_CATEGORIES];
    int rank_count = srch_category_ranks(registry, ranks, MAX_CATEGORIES, 3);
    for (int i = 0; i < rank_count; ++i) {
        snprintf(line, sizeof(line), "RANK %d %s %" PRId64, i + 1,
                 ranks[i].name, ranks[i].spent);
        resp_push(result, line);
    }
}

void met_category(const Registry *registry, const char *category, CommandResult *result) {
    Expense selected[MAX_EXPENSES];
    int64_t values[MAX_EXPENSES];
    int count = srch_category(registry, category, selected, MAX_EXPENSES);
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        values[i] = selected[i].amount;
        total += selected[i].amount;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_i64);
    int64_t mean = count == 0 ? 0 : total / count;
    int64_t median = 0;
    if (count > 0) {
        median = values[count / 2];
        if (count % 2 == 0) {
            median = (values[count / 2 - 1] + median) / 2;
        }
    }
    int64_t p90 = 0;
    if (count > 0) {
        int64_t index = (9 * (int64_t)count + 9) / 10 - 1;
        if (index < 0) {
            index = 0;
        }
        p90 = values[index];
    }
    int64_t maximum = count == 0 ? 0 : values[count - 1];
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line),
             "CATEGORY %s spent=%" PRId64 " count=%d mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64,
             category, total, count, mean, median, p90, maximum);
    resp_push(result, line);
    for (int i = 0; i < count; ++i) {
        snprintf(line, sizeof(line), "EXPENSE %s %" PRId64 " %d %s",
                 selected[i].ident, selected[i].amount, selected[i].day,
                 selected[i].category);
        resp_push(result, line);
    }
}

void met_render_top(const Registry *registry, int64_t limit, CommandResult *result) {
    Expense selected[MAX_EXPENSES];
    int count = srch_ranked(registry, limit, selected, MAX_EXPENSES);
    char line[OUT_LINE_MAX];
    for (int i = 0; i < count; ++i) {
        snprintf(line, sizeof(line), "TOP %d %s %" PRId64 " %s %d",
                 i + 1, selected[i].ident, selected[i].amount,
                 selected[i].category, selected[i].day);
        resp_push(result, line);
    }
    snprintf(line, sizeof(line), "TOPN total=%" PRId64 " count=%d",
             srch_total(selected, count), count);
    resp_push(result, line);
}
