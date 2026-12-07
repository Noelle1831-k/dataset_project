#include "common.h"

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int pct) {
    if (count <= 0) {
        return 0;
    }
    int index = ((count - 1) * pct) / 100;
    return values[index];
}

void met_format_row(const Category *category, char *buf, size_t cap) {
    snprintf(buf, cap,
             "ROW name=%s budget=%" PRId64 " spent=%" PRId64 " util=%" PRId64
             " status=%s count=%" PRId64,
             category->name, category->budget, category->spent,
             dom_util_bp(category->spent, category->budget),
             dom_status_of(category->spent, category->budget), category->count);
}

void met_rank_line(int position, const Category *category, int64_t value, char *buf,
                   size_t cap) {
    snprintf(buf, cap, "RANK %d name=%s value=%" PRId64 " spent=%" PRId64
                       " budget=%" PRId64 " util=%" PRId64,
             position, category->name, value, category->spent, category->budget,
             dom_util_bp(category->spent, category->budget));
}

int met_build_report(Engine *engine, char out[][P236_MAX_LINE], int cap) {
    Registry *repo = &engine->repo;
    int64_t budgets[P236_MAX_RESULTS];
    int budget_count = reg_budgets(repo, budgets, P236_MAX_RESULTS);
    int64_t budget_total = reg_total_budget(repo);
    int64_t spent_total = reg_total_spent(repo);
    if (cap < 1) {
        return -1;
    }
    snprintf(out[0], P236_MAX_LINE,
             "REPORT cats=%d income=%" PRId64 " budget=%" PRId64 " spent=%" PRId64
             " remaining=%" PRId64 " util=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " over=%" PRId64,
             (int)reg_count(repo), engine->income, budget_total, spent_total,
             engine->income - spent_total, dom_util_bp(spent_total, budget_total),
             met_median(budgets, budget_count), met_percentile(budgets, budget_count, 90),
             reg_over_count(repo));
    Category *over[P236_MAX_RESULTS];
    int over_count = 0;
    for (size_t index = 0; index < repo->len; ++index) {
        Category *item = &repo->items[index];
        if (dom_overspend_of(item->spent, item->budget) > 0) {
            over[over_count] = item;
            over_count += 1;
        }
    }
    srch_sort(over, over_count, "overspend");
    int limit = over_count < P236_ADVICE_LIMIT ? over_count : P236_ADVICE_LIMIT;
    if (1 + limit > cap) {
        return -1;
    }
    for (int index = 0; index < limit; ++index) {
        int64_t gap = dom_overspend_of(over[index]->spent, over[index]->budget);
        snprintf(out[index + 1], P236_MAX_LINE,
                 "ADVICE name=%s overspend=%" PRId64 " cut=%" PRId64,
                 over[index]->name, gap, gap);
    }
    return 1 + limit;
}
