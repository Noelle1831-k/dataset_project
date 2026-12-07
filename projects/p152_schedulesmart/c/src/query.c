#include "app.h"

int sum_durations(const Store *store) {
    int total = 0;
    for (int i = 0; i < store->count; i += 1) {
        total += store->items[i].dur;
    }
    return total;
}

void sorted_durations(const Store *store, int *values, int *size) {
    int count = store->count;
    for (int i = 0; i < count; i += 1) {
        values[i] = store->items[i].dur;
    }
    for (int i = 1; i < count; i += 1) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
    }
    *size = count;
}

void priority_counts(const Store *store, int counts[5]) {
    for (int level = 0; level < 5; level += 1) {
        counts[level] = 0;
    }
    for (int i = 0; i < store->count; i += 1) {
        int level = store->items[i].prio;
        if (level < 1 || level > 5) {
            continue;
        }
        counts[level - 1] += 1;
    }
}

Tightest tightest_slack(const Store *store) {
    Tightest best;
    best.id[0] = '\0';
    best.slack = 0;
    best.found = false;
    for (int i = 0; i < store->count; i += 1) {
        const Task *task = &store->items[i];
        int slack = task->deadline * DAY_CAPACITY - task->dur;
        if (!best.found || slack < best.slack) {
            strcpy(best.id, task->id);
            best.slack = slack;
            best.found = true;
        } else if (slack == best.slack && strcmp(task->id, best.id) < 0) {
            strcpy(best.id, task->id);
        }
    }
    return best;
}

LoadInfo classify_load(const Store *store) {
    LoadInfo info;
    info.heavy = 0;
    info.urgent = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Task *task = &store->items[i];
        if (task->dur >= 240) {
            info.heavy += 1;
        }
        if (task->prio >= 4) {
            info.urgent += 1;
        }
    }
    return info;
}

int next_free_day(const int *used, int deadline, int dur, int capacity) {
    int day = 1;
    while (day <= deadline) {
        if (used[day] + dur <= capacity) {
            return day;
        }
        day += 1;
    }
    return 0;
}
