#include "common.h"

static int srch_compare(const void *left_ptr, const void *right_ptr)
{
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    int id_order;
    if (left->value != right->value) {
        return left->value > right->value ? -1 : 1;
    }
    id_order = strcmp(left->plan->id, right->plan->id);
    return id_order;
}

i64 srch_metric_value(const Plan *plan, const char *metric)
{
    PlanTotals totals = met_plan_totals(plan);
    if (strcmp(metric, "VOLUME") == 0) {
        return totals.volume;
    }
    if (strcmp(metric, "STRAIN") == 0) {
        return totals.strain;
    }
    return (i64)totals.count;
}

int srch_rank(Registry *reg, const char *sport, const char *metric, int limit,
              RankRow *rows, int capacity)
{
    int index;
    int count = 0;
    for (index = 0; index < reg_count(reg); ++index) {
        Plan *plan = reg_at(reg, index);
        if (plan != NULL && strcmp(plan->sport, sport) == 0 &&
            count < capacity) {
            rows[count].plan = plan;
            rows[count].value = srch_metric_value(plan, metric);
            ++count;
        }
    }
    qsort(rows, (size_t)count, sizeof(RankRow), srch_compare);
    if (count > limit) {
        count = limit;
    }
    return count;
}

int srch_filter_sessions(const Plan *plan, i64 minimum_strain,
                         const Session **out, int capacity)
{
    int index;
    int count = 0;
    for (index = 0; index < plan->session_count; ++index) {
        if (plan->sessions[index].strain >= minimum_strain && count < capacity) {
            out[count] = &plan->sessions[index];
            ++count;
        }
    }
    return count;
}

int srch_sport_count(Registry *reg, const char *sport)
{
    int index;
    int count = 0;
    for (index = 0; index < reg_count(reg); ++index) {
        Plan *plan = reg_at(reg, index);
        if (plan != NULL && strcmp(plan->sport, sport) == 0) {
            ++count;
        }
    }
    return count;
}
