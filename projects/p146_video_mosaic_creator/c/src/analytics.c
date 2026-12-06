#include "app.h"

static int value_compare(const void *left_value, const void *right_value) {
    long long left = *(const long long *)left_value;
    long long right = *(const long long *)right_value;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

long long median_value(long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), value_compare);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int stats_report(Store *store, const char *pid, Err *err) {
    Project *project = find_project(store, pid);
    if (project == NULL) {
        return fail(err, "NOT_FOUND");
    }
    long long values[MAX_CLIPS];
    long long raw_total = 0;
    long long eff_total = 0;
    int count = 0;
    int index = 0;
    while (index < store->clip_count) {
        Clip *clip = &store->clips[index];
        if (clip->active && strcmp(clip->project_id, pid) == 0) {
            raw_total += clip->duration_ms;
            values[count] = effective_ms(clip);
            eff_total += values[count];
            count += 1;
        }
        index += 1;
    }
    long long minimum = 0;
    long long maximum = 0;
    if (count > 0) {
        qsort(values, (size_t)count, sizeof(long long), value_compare);
        minimum = values[0];
        maximum = values[count - 1];
    }
    long long median = median_value(values, count);
    long long mean = count > 0 ? eff_total / (long long)count : 0;
    int coverage = count * 10000 / cell_count(project);
    printf("STATS %s clips=%d raw=%lld eff=%lld mean=%lld median=%lld "
           "min=%lld max=%lld coverage=%d\n",
           pid, count, raw_total, eff_total, mean, median, minimum, maximum, coverage);
    return 1;
}
