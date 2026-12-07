#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) return 0;
    int64_t ordered[MAX_CATS];
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_values);
    int index = (count - 1) * percent / 100;
    return ordered[index];
}

void met_calculate(const User *user, Report *report) {
    memset(report, 0, sizeof(*report));
    int64_t spends[MAX_CATS];
    for (int i = 0; i < user->nb; i++) spends[i] = user->bspent[i];
    int64_t total = reg_total_spent(user);
    int64_t total_limit = reg_total_limit(user);
    report->income = user->income;
    report->spent = total;
    report->remaining = user->income - total;
    report->target = user->income * user->savings / 10000;
    if (total_limit > 0) {
        report->utilization = total * 10000 / total_limit;
    } else {
        report->utilization = total > 0 ? 10000 : 0;
    }
    report->mean = user->nb == 0 ? 0 : total / user->nb;
    report->median = met_percentile(spends, user->nb, 50);
    report->p95 = met_percentile(spends, user->nb, 95);
    for (int i = 0; i < user->nb; i++) {
        if (user->bspent[i] > user->blimit[i]) report->over++;
    }
    int64_t allocation = total * 10000 / user->income;
    if (total > user->income) report->status = "DEFICIT";
    else if (allocation >= 9000) report->status = "CRITICAL";
    else if (allocation >= 7000) report->status = "WATCH";
    else report->status = "HEALTHY";
}

void met_render(const char *uid, const Report *report, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT id=%s income=%" PRId64 " spent=%" PRId64 " remaining=%" PRId64
             " target=%" PRId64 " util=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p95=%" PRId64 " over=%d status=%s",
             uid, report->income, report->spent, report->remaining, report->target,
             report->utilization, report->mean, report->median, report->p95,
             report->over, report->status);
}
