#include "app.h"

Summary summarize(Store *store) {
    Summary data;
    data.active = store_size(store);
    data.total = 0;
    data.mean = 0;
    data.max_dur = 0;
    data.fixed = 0;
    data.prio_sum = 0;
    int i = 0;
    while (i < store->count) {
        const Task *task = &store->tasks[i];
        data.total += task->dur;
        if (task->dur > data.max_dur) {
            data.max_dur = task->dur;
        }
        if (task->fixed == 1) {
            data.fixed += 1;
        }
        data.prio_sum += task->prio;
        i += 1;
    }
    if (data.active > 0) {
        data.mean = data.total / data.active;
    }
    return data;
}

void stats_line(Store *store, char *buf) {
    Summary data = summarize(store);
    snprintf(buf, MAX_LINE_LEN, "STATS %d %d %d %d %d %d", data.active, data.total,
             data.mean, data.max_dur, data.fixed, data.prio_sum);
}

void hist_line(Store *store, History *hist, char *buf) {
    snprintf(buf, MAX_LINE_LEN, "HIST %d %d", history_depth(hist), store->applied);
}

void render_stats(Store *store, const char *mode, Lines *out) {
    char buf[MAX_LINE_LEN];
    stats_line(store, buf);
    lines_addf(out, "%s", buf);
    if (strcmp(mode, "LOAD") == 0) {
        Summary data = summarize(store);
        long long used = 0;
        int capacity = store_capacity(store);
        if (capacity > 0) {
            used = (long long)data.total * 10000LL / (long long)capacity;
        }
        lines_addf(out, "LOAD %lld", used);
    }
}
