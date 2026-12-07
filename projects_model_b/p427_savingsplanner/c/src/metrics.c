#include "common.h"

int64_t met_mean_floor(const int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += values[i];
    }
    return total / (int64_t)count;
}

int64_t met_median_floor(const int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    int64_t ordered[MAX_GOALS];
    for (int i = 0; i < count; i += 1) {
        ordered[i] = values[i];
    }
    for (int i = 1; i < count; i += 1) {
        int64_t key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = key;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_percent_of(int64_t bp)
{
    return bp / 100;
}

void met_income(const char *txn_id, int64_t amount, int64_t total_income, int64_t net)
{
    printf("OK INCOME id=%s amount=%" PRId64 " total_income=%" PRId64
           " net=%" PRId64 "\n", txn_id, amount, total_income, net);
}

void met_expense(const char *txn_id, int64_t amount, int64_t total_expense, int64_t net)
{
    printf("OK EXPENSE id=%s amount=%" PRId64 " total_expense=%" PRId64
           " net=%" PRId64 "\n", txn_id, amount, total_expense, net);
}

void met_goal(const DomGoal *goal)
{
    printf("OK GOAL id=%s target=%" PRId64 " due=%" PRId64 " status=%s\n",
           goal->id, goal->target_cents, goal->due_day,
           dom_status(dom_scale_bp(goal->funded_cents, goal->target_cents)));
}

void met_fund(const DomGoal *goal, int64_t amount)
{
    printf("OK FUND id=%s amount=%" PRId64 " funded=%" PRId64
           " progress_bp=%" PRId64 " status=%s\n",
           goal->id, amount, goal->funded_cents,
           dom_scale_bp(goal->funded_cents, goal->target_cents),
           dom_status(dom_scale_bp(goal->funded_cents, goal->target_cents)));
}

void met_alert(const char *goal_id, int64_t threshold)
{
    printf("ALERT THRESHOLD id=%s bp=%" PRId64 "\n", goal_id, threshold);
}

void met_report(const DomGoal *goal)
{
    printf("REPORT id=%s target=%" PRId64 " funded=%" PRId64 " gap=%" PRId64
           " progress_bp=%" PRId64 " status=%s due=%" PRId64 "\n",
           goal->id, goal->target_cents, goal->funded_cents,
           dom_gap(goal->funded_cents, goal->target_cents),
           dom_scale_bp(goal->funded_cents, goal->target_cents),
           dom_status(dom_scale_bp(goal->funded_cents, goal->target_cents)),
           goal->due_day);
}

void met_summary(const Registry *reg)
{
    int64_t sum_target = 0;
    int64_t sum_funded = 0;
    int64_t sum_gap = 0;
    int64_t values[MAX_GOALS];
    int value_count = 0;
    reg_summarize(reg, &sum_target, &sum_funded, &sum_gap, values, &value_count);
    int64_t aggregate_bp = 0;
    if (sum_target > 0) {
        aggregate_bp = (sum_funded * BP_SCALE) / sum_target;
        if (aggregate_bp > BP_SCALE) {
            aggregate_bp = BP_SCALE;
        }
    }
    const char *top_name = "none";
    int64_t top_amount = 0;
    reg_top_expense(reg, &top_name, &top_amount);
    printf("SUMMARY goals=%d target=%" PRId64 " funded=%" PRId64 " gap=%" PRId64
           " progress_bp=%" PRId64 " mean_bp=%" PRId64 " median_bp=%" PRId64
           " complete=%d net=%" PRId64 " income=%" PRId64 " expense=%" PRId64
           " top_expense=%s top_expense_amount=%" PRId64 "\n",
           reg_goal_count(reg), sum_target, sum_funded, sum_gap, aggregate_bp,
           met_mean_floor(values, value_count), met_median_floor(values, value_count),
           reg_complete_count(reg), reg_net(reg), reg->income_cents,
           reg->expense_cents, top_name, top_amount);
}

void met_rollback(int64_t steps, int64_t restored, int goal_count, int64_t net)
{
    printf("ROLLBACK n=%" PRId64 " restored=%" PRId64 " goals=%d net=%" PRId64 "\n",
           steps, restored, goal_count, net);
}
