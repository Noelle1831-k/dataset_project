#include "common.h"

static int met_compare_int(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_score(const Workspace *workspace)
{
    int64_t coverage = dom_coverage_bp(workspace);
    int64_t base = (coverage * 70) / 10000;
    int64_t bonus = workspace->priority * 4;
    if (strcmp(workspace->status, "MERGED") == 0) {
        bonus += 10;
    }
    int64_t raw = base + bonus - workspace->conflicts * 6;
    if (raw < 0) {
        return 0;
    }
    if (raw > 100) {
        return 100;
    }
    return raw;
}

int64_t met_mean(const Workspace *items, int count)
{
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += met_score(&items[index]);
    }
    return total / (int64_t)count;
}

int64_t met_median_lines(const Workspace *items, int count)
{
    if (count <= 0) {
        return 0;
    }
    int64_t values[REG_MAX_ITEMS];
    for (int index = 0; index < count; index++) {
        values[index] = items[index].lines;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_int);
    int middle = (count - 1) / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle] + values[middle + 1]) / 2;
}

int64_t met_percentile(const Workspace *items, int count, int64_t percent)
{
    if (count <= 0) {
        return 0;
    }
    int64_t values[REG_MAX_ITEMS];
    for (int index = 0; index < count; index++) {
        values[index] = met_score(&items[index]);
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_int);
    int index = (int)(((int64_t)(count - 1) * percent) / 100);
    return values[index];
}

void met_detail(const Workspace *workspace, char *buffer, size_t size)
{
    snprintf(buffer, size,
             "DETAIL id=%s owner=%s lines=%" PRId64 " reviewed=%" PRId64
             " coverage_bp=%" PRId64 " conflicts=%" PRId64 " priority=%" PRId64
             " status=%s rev=%" PRId64 " score=%" PRId64,
             workspace->id, workspace->owner, workspace->lines, workspace->reviewed,
             dom_coverage_bp(workspace), workspace->conflicts, workspace->priority,
             workspace->status, workspace->rev, met_score(workspace));
}

void met_result(const Workspace *items, int count, char *buffer, size_t size)
{
    snprintf(buffer, size,
             "RESULT count=%d mean=%" PRId64 " max=%" PRId64 " p90=%" PRId64
             " median_lines=%" PRId64,
             count, met_mean(items, count), met_percentile(items, count, 100),
             met_percentile(items, count, 90), met_median_lines(items, count));
}

void met_row(int rank, const Workspace *workspace, char *buffer, size_t size)
{
    snprintf(buffer, size, "ROW rank=%d id=%s score=%" PRId64 " lines=%" PRId64 " status=%s",
             rank, workspace->id, met_score(workspace), workspace->lines, workspace->status);
}
