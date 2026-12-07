#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t median_value(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t p90_value(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int index = (9 * count + 9) / 10 - 1;
    return values[index];
}

void met_calculate(const Engine *engine, ReportValues *values) {
    StatusCounts counts = reg_status_counts(&engine->reg);
    int64_t costs[MAX_NODES];
    int64_t tier_sum = 0;
    memset(values, 0, sizeof(*values));
    values->nodes = engine->reg.count;
    values->maxed = counts.maxed;
    values->learned = counts.learned;
    values->locked = counts.locked;
    values->available = counts.available;
    values->budget = engine->budget;
    values->spent = reg_total_spent(&engine->reg);
    values->left = values->budget - values->spent;
    for (int i = 0; i < engine->reg.count; i++) {
        costs[i] = engine->reg.nodes[i].cost;
        tier_sum += engine->reg.nodes[i].tier;
    }
    qsort(costs, (size_t)engine->reg.count, sizeof(int64_t), cmp_i64);
    values->median_cost = median_value(costs, engine->reg.count);
    values->p90_cost = p90_value(costs, engine->reg.count);
    if (values->nodes > 0) {
        values->completion_bp = values->maxed * 10000 / values->nodes;
        values->avg_tier_bp = tier_sum * 10000 / values->nodes;
    }
    for (int i = 0; i < engine->reg.count; i++) {
        if (costs[i] > values->median_cost * 2) {
            values->outliers++;
        }
    }
}

void met_render_node(const Node *node, const char *status, int64_t missing,
                     char out[OUT_LINE_MAX]) {
    const char *parent = node->prereq[0] == '\0' ? "NONE" : node->prereq;
    snprintf(out, OUT_LINE_MAX,
             "NODE id=%s tier=%d cost=%" PRId64 " max=%d ranks=%d status=%s "
             "prereq=%s need=%" PRId64 " score=%" PRId64,
             node->id, node->tier, node->cost, node->max_rank, node->ranks,
             status, parent, missing, dom_score(node));
}

void met_render_report(const ReportValues *values, char out[512]) {
    snprintf(out, 512,
             "REPORT nodes=%" PRId64 " maxed=%" PRId64 " learned=%" PRId64
             " locked=%" PRId64 " available=%" PRId64 " budget=%" PRId64
             " spent=%" PRId64 " left=%" PRId64 " completion_bp=%" PRId64
             " avg_tier_bp=%" PRId64 " median_cost=%" PRId64
             " p90_cost=%" PRId64 " outliers=%" PRId64,
             values->nodes, values->maxed, values->learned, values->locked,
             values->available, values->budget, values->spent, values->left,
             values->completion_bp, values->avg_tier_bp, values->median_cost,
             values->p90_cost, values->outliers);
}
