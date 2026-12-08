#include "common.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int met_mean(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    return (int)(total / count);
}

int met_median(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int ordered[MAX_PLANETS];
    memcpy(ordered, values, (size_t)count * sizeof(int));
    qsort(ordered, (size_t)count, sizeof(int), compare_ints);
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    int64_t sum = (int64_t)ordered[middle - 1] + ordered[middle];
    return (int)(sum / 2);
}

int met_percentile(const int *values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int ordered[MAX_PLANETS];
    memcpy(ordered, values, (size_t)count * sizeof(int));
    qsort(ordered, (size_t)count, sizeof(int), compare_ints);
    int rank = (percent * count + 99) / 100;
    int index = rank > 0 ? rank - 1 : 0;
    if (index >= count) {
        index = count - 1;
    }
    return ordered[index];
}

void met_report(const Registry *reg, char *out, size_t cap) {
    const Planet *planets[MAX_PLANETS];
    int resources[MAX_PLANETS];
    int scores[MAX_PLANETS];
    int total = reg_sorted(reg, planets, MAX_PLANETS);
    for (int index = 0; index < total; index++) {
        resources[index] = planets[index]->resource;
        scores[index] = dom_score(planets[index]);
    }
    int low = 0;
    int high = 0;
    srch_metric_span(reg, FLD_SCORE, &low, &high);
    int hazard = reg_status_count(reg, "HAZARD");
    const char *outlier_id = "none";
    int outlier_deviation = 0;
    if (total > 0) {
        int mean_score = met_mean(scores, total);
        int best = -1;
        for (int index = 0; index < total; index++) {
            int deviation = scores[index] >= mean_score
                ? scores[index] - mean_score : mean_score - scores[index];
            if (deviation > best) {
                best = deviation;
                outlier_deviation = deviation;
                outlier_id = planets[index]->id;
            }
        }
    }
    snprintf(out, cap,
             "REPORT planets=%d resource_mean=%d resource_median=%d "
             "score_p90=%d score_min=%d score_max=%d hazard=%d\n"
             "STATUS thriving=%d stable=%d fragile=%d hazard=%d\n"
             "OUTLIER id=%s deviation=%d\n",
             total, met_mean(resources, total), met_median(resources, total),
             met_percentile(scores, total, 90), low, high, hazard,
             reg_status_count(reg, "THRIVING"), reg_status_count(reg, "STABLE"),
             reg_status_count(reg, "FRAGILE"), hazard, outlier_id,
             outlier_deviation);
}
