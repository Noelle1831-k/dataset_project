#include "common.h"

static bool metric_before(const Metrics *left, const Metrics *right,
                          const char *metric) {
    int64_t left_value = met_value(left, metric);
    int64_t right_value = met_value(right, metric);
    if (left_value != right_value) {
        return left_value > right_value;
    }
    if (left->adherence != right->adherence) {
        return left->adherence > right->adherence;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    return strcmp(left->id, right->id) < 0;
}

void srch_eligible(const Registry *registry, const char *metric, int64_t minimum,
                   bool has_priority, int64_t priority, MetricsList *out) {
    out->count = 0;
    for (int index = 0; index < registry->count; ++index) {
        Metrics stats = met_evaluate(&registry->items[index]);
        if (has_priority && stats.priority != priority) {
            continue;
        }
        if (met_value(&stats, metric) < minimum) {
            continue;
        }
        out->rows[out->count] = stats;
        out->count += 1;
    }
}

void srch_leaderboard(const Registry *registry, const char *metric, int64_t limit,
                      bool has_priority, int64_t priority, int64_t minimum,
                      MetricsList *out) {
    srch_eligible(registry, metric, minimum, has_priority, priority, out);
    for (int index = 1; index < out->count; ++index) {
        Metrics key = out->rows[index];
        int position = index - 1;
        while (position >= 0 && metric_before(&key, &out->rows[position], metric)) {
            out->rows[position + 1] = out->rows[position];
            position -= 1;
        }
        out->rows[position + 1] = key;
    }
    if (out->count > limit) {
        out->count = (int)limit;
    }
}
