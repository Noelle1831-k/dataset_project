#include "common.h"

static int ascending(const void *left, const void *right)
{
    const int first = *(const int *)left;
    const int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

static void ordered_copy(const int *values, int count, int *out)
{
    int index = 0;
    for (index = 0; index < count; index += 1) {
        out[index] = values[index];
    }
    if (count > 1) {
        qsort(out, (size_t)count, sizeof(int), ascending);
    }
}

long long met_mean(const int *values, int count)
{
    long long total = 0;
    int index = 0;
    if (count < 1) {
        return 0;
    }
    for (index = 0; index < count; index += 1) {
        total += values[index];
    }
    return total / count;
}

long long met_median(const int *values, int count)
{
    int ordered[SCHED_CAP];
    int middle = 0;
    if (count < 1) {
        return 0;
    }
    ordered_copy(values, count, ordered);
    middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return ((long long)ordered[middle - 1] + ordered[middle]) / 2;
}

long long met_p90(const int *values, int count)
{
    int ordered[SCHED_CAP];
    int index = 0;
    if (count < 1) {
        return 0;
    }
    ordered_copy(values, count, ordered);
    index = (count * 90) / 100;
    if (index >= count) {
        index = count - 1;
    }
    return ordered[index];
}

static int count_flow(const Task *tasks, int count, FlowMode wanted)
{
    int total = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        if (dom_flow(&tasks[index]) == wanted) {
            total += 1;
        }
    }
    return total;
}

StatusCode met_report(const Registry *reg)
{
    Task tasks[SCHED_CAP];
    int pri[SCHED_CAP];
    int dur[SCHED_CAP];
    int count = 0;
    int index = 0;
    int outliers = 0;
    long long planned = 0;
    long long span = 0;
    long long dur_mean = 0;
    long long rate = 0;
    reg_all(reg, tasks, &count);
    reg_totals(reg, &planned, &span);
    for (index = 0; index < count; index += 1) {
        pri[index] = tasks[index].pri;
        dur[index] = tasks[index].dur;
    }
    dur_mean = met_mean(dur, count);
    for (index = 0; index < count; index += 1) {
        if (dur[index] > dur_mean * 2) {
            outliers += 1;
        }
    }
    if (span > 0) {
        rate = planned * 10000 / span;
    }
    printf("REPORT count=%d done=%d active=%d pending=%d\n", count,
           count_flow(tasks, count, FLOW_DONE), count_flow(tasks, count, FLOW_ACTIVE),
           count_flow(tasks, count, FLOW_PENDING));
    printf("PRI mean=%lld median=%lld p90=%lld\n", met_mean(pri, count), met_median(pri, count),
           met_p90(pri, count));
    printf("DUR mean=%lld median=%lld p90=%lld outliers=%d\n", dur_mean, met_median(dur, count),
           met_p90(dur, count), outliers);
    printf("UTIL planned=%lld span=%lld rate=%lld\n", planned, span, rate);
    return ST_OK;
}
