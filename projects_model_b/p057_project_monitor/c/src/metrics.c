#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int64_t integer_median(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t nearest_rank_p90(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int index = ((count - 1) * 9) / 10;
    return values[index];
}

void met_summary(const Project *projects, int count, Summary *summary) {
    memset(summary, 0, sizeof(*summary));
    if (count == 0) {
        return;
    }
    int64_t progress[REG_MAX];
    for (int index = 0; index < count; index++) {
        progress[index] = projects[index].progress;
        summary->budget += projects[index].budget;
        summary->spent += projects[index].spent;
        summary->risk_mean += dom_risk(&projects[index]);
        if (dom_risk(&projects[index]) >= RISK_CRITICAL) {
            summary->outliers++;
        }
        if (projects[index].progress >= PROGRESS_MAX) {
            summary->done++;
        }
        if (strcmp(dom_status(&projects[index]), "critical") == 0) {
            summary->critical++;
        }
    }
    qsort(progress, (size_t)count, sizeof(int64_t), compare_i64);
    summary->count = count;
    if (summary->budget != 0) {
        summary->utilization = (summary->spent * 10000) / summary->budget;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += progress[index];
    }
    summary->avg_progress = total / count;
    summary->median_progress = integer_median(progress, count);
    summary->p90_progress = nearest_rank_p90(progress, count);
    summary->risk_mean /= count;
}

void met_print_report(const Registry *registry) {
    Summary summary;
    met_summary(registry->items, registry->count, &summary);
    printf("OK REPORT count=%" PRId64 " total_budget=%" PRId64
           " total_spent=%" PRId64 " utilization_bp=%" PRId64
           " avg_progress=%" PRId64 " median_progress=%" PRId64
           " p90_progress=%" PRId64 " risk_mean=%" PRId64
           " outliers=%" PRId64 " done=%" PRId64 " critical=%" PRId64 "\n",
           summary.count, summary.budget, summary.spent, summary.utilization,
           summary.avg_progress, summary.median_progress, summary.p90_progress,
           summary.risk_mean, summary.outliers, summary.done, summary.critical);
}

void met_print_project(const Project *project) {
    printf("PROJECT id=%s status=%s budget=%" PRId64 " deadline=%" PRId64
           " progress=%" PRId64 " spent=%" PRId64 " risk=%" PRId64 "\n",
           project->ident, dom_status(project), project->budget,
           project->deadline, project->progress, project->spent,
           dom_risk(project));
}
