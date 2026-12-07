#include "common.h"

static int compare_minutes(const void *left_raw, const void *right_raw) {
    int64_t left = *(const int64_t *)left_raw;
    int64_t right = *(const int64_t *)right_raw;
    return (left > right) - (left < right);
}

int met_report(const Route *routes, size_t count, char *out, size_t capacity) {
    if (count == 0) {
        snprintf(out, capacity,
                 "REPORT count=0 minutes_total=0 minutes_mean=0 "
                 "minutes_median=0 minutes_p95=0 cost_total=0 "
                 "score_min=0 score_max=0");
        return 0;
    }
    int64_t *minutes = (int64_t *)malloc(count * sizeof(int64_t));
    if (minutes == NULL) {
        return cli_fail("INTERNAL");
    }
    int64_t total = 0;
    int64_t cost_total = 0;
    int64_t score_min = dom_score(&routes[0]);
    int64_t score_max = score_min;
    for (size_t index = 0; index < count; ++index) {
        minutes[index] = dom_minutes(&routes[index]);
        total += minutes[index];
        cost_total += routes[index].cost;
        int64_t score = dom_score(&routes[index]);
        if (score < score_min) {
            score_min = score;
        }
        if (score > score_max) {
            score_max = score;
        }
    }
    qsort(minutes, count, sizeof(int64_t), compare_minutes);
    int64_t median = minutes[(count - 1) / 2];
    int64_t p95 = minutes[(95 * (count - 1)) / 100];
    int used = snprintf(out, capacity,
                        "REPORT count=%zu minutes_total=%" PRId64
                        " minutes_mean=%" PRId64 " minutes_median=%" PRId64
                        " minutes_p95=%" PRId64 " cost_total=%" PRId64
                        " score_min=%" PRId64 " score_max=%" PRId64,
                        count, total, total / (int64_t)count, median, p95,
                        cost_total, score_min, score_max);
    free(minutes);
    if (used < 0 || (size_t)used >= capacity) {
        return cli_fail("INTERNAL");
    }
    const char *modes[] = {"WALK", "BUS", "CAR"};
    for (size_t mode_index = 0; mode_index < 3; ++mode_index) {
        int64_t group_count = 0;
        int64_t group_minutes = 0;
        int64_t group_cost = 0;
        for (size_t index = 0; index < count; ++index) {
            if (strcmp(routes[index].mode, modes[mode_index]) == 0) {
                group_count++;
                group_minutes += dom_minutes(&routes[index]);
                group_cost += routes[index].cost;
            }
        }
        if (group_count == 0) {
            continue;
        }
        size_t available = capacity - (size_t)used;
        int added = snprintf(out + used, available,
                             "\nMODE %s count=%" PRId64 " minutes=%" PRId64
                             " cost=%" PRId64,
                             modes[mode_index], group_count, group_minutes,
                             group_cost);
        if (added < 0 || (size_t)added >= available) {
            return cli_fail("INTERNAL");
        }
        used += added;
    }
    return 0;
}
