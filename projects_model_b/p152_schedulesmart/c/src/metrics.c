#include "common.h"

static int cmp_int64(const void *first, const void *second)
{
    int64_t left = *(const int64_t *)first;
    int64_t right = *(const int64_t *)second;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

static int64_t percentile_index(int64_t count, int64_t percent)
{
    if (count <= 0) {
        return 0;
    }
    return (count - 1) * percent / 100;
}

void met_summarize(const Task *tasks, int count, Stats *stats)
{
    int index;
    int64_t duration_sum = 0;
    int64_t priority_sum = 0;
    int64_t *durations;
    int64_t *priorities;

    memset(stats, 0, sizeof(*stats));
    stats->total = count;
    if (count <= 0) {
        return;
    }
    durations = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    priorities = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (durations == NULL || priorities == NULL) {
        free(durations);
        free(priorities);
        return;
    }
    for (index = 0; index < count; ++index) {
        durations[index] = tasks[index].duration;
        priorities[index] = tasks[index].priority;
        duration_sum += tasks[index].duration;
        priority_sum += tasks[index].priority;
        if (tasks[index].priority >= 80) {
            ++stats->high_priority;
        }
    }
    qsort(durations, (size_t)count, sizeof(int64_t), cmp_int64);
    qsort(priorities, (size_t)count, sizeof(int64_t), cmp_int64);
    stats->mean_duration = duration_sum / count;
    stats->mean_priority = priority_sum / count;
    stats->median_duration = durations[count / 2];
    if (count % 2 == 0) {
        stats->median_duration = (durations[count / 2 - 1] + durations[count / 2]) / 2;
    }
    stats->p90_priority = priorities[percentile_index(count, 90)];
    free(durations);
    free(priorities);
}

void met_render(const Stats *stats, char *buffer, size_t capacity)
{
    snprintf(buffer, capacity,
             "REPORT total=%" PRId64 " mean_duration=%" PRId64
             " median_duration=%" PRId64 " mean_priority=%" PRId64
             " p90_priority=%" PRId64 " high_priority=%" PRId64,
             stats->total, stats->mean_duration, stats->median_duration,
             stats->mean_priority, stats->p90_priority, stats->high_priority);
}
