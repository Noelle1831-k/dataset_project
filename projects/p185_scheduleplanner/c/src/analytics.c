#include "app.h"

long long mean_duration(const Task *tasks, int n) {
    long long total = 0;
    int i = 0;
    for (i = 0; i < n; i += 1) {
        total += tasks[i].dur;
    }
    if (n <= 0) {
        return 0;
    }
    return total / (long long)n;
}

long long median_duration(const Task *tasks, int n) {
    long long durations[MAX_TASKS];
    long long key = 0;
    int i = 0;
    int j = 0;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i += 1) {
        durations[i] = tasks[i].dur;
    }
    for (i = 1; i < n; i += 1) {
        key = durations[i];
        j = i - 1;
        while (j >= 0 && durations[j] > key) {
            durations[j + 1] = durations[j];
            j -= 1;
        }
        durations[j + 1] = key;
    }
    return durations[(n - 1) / 2];
}

long long planned_span(const Task *tasks, int n, long long *minutes) {
    long long low = -1;
    long long high = -1;
    long long planned_minutes = 0;
    int i = 0;
    for (i = 0; i < n; i += 1) {
        const Task *task = &tasks[i];
        if (task->status == STATUS_PLANNED) {
            planned_minutes += task->dur;
            if (low < 0 || task->start < low) {
                low = task->start;
            }
            if (high < 0 || task->end > high) {
                high = task->end;
            }
        }
    }
    *minutes = planned_minutes;
    if (low < 0 || high <= low) {
        return 0;
    }
    return high - low;
}

long long utilization(const Task *tasks, int n) {
    long long minutes = 0;
    long long span = planned_span(tasks, n, &minutes);
    if (span <= 0) {
        return 0;
    }
    return (minutes * 1000) / span;
}

void stats_line(const Store *state, char *buf, size_t cap) {
    long long total_dur = 0;
    long long minutes = 0;
    long long span = 0;
    int pending = count_status(state, STATUS_PENDING);
    int planned = count_status(state, STATUS_PLANNED);
    int done = count_status(state, STATUS_DONE);
    int i = 0;
    for (i = 0; i < state->count; i += 1) {
        total_dur += state->tasks[i].dur;
    }
    span = planned_span(state->tasks, state->count, &minutes);
    snprintf(buf, cap, "STATS %d %d %d %d %lld %lld %lld %lld %lld",
             state->count,
             pending,
             planned,
             done,
             total_dur,
             mean_duration(state->tasks, state->count),
             median_duration(state->tasks, state->count),
             span,
             utilization(state->tasks, state->count));
}
