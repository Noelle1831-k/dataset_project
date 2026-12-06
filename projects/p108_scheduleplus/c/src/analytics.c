#include "app.h"

Stats summarize(const TaskStore *store) {
    Stats s;
    s.n = store->count;
    s.minutes = 0;
    s.mean = 0;
    s.util = 0;
    s.hi = 0;
    s.lo = 0;
    int i = 0;
    while (i < store->count) {
        const Task *task = &store->tasks[i];
        s.minutes += task->duration;
        if (task->priority == 5) {
            s.hi += 1;
        }
        if (task->priority <= 2) {
            s.lo += 1;
        }
        i += 1;
    }
    if (s.n > 0) {
        s.mean = s.minutes / s.n;
    }
    s.util = s.minutes * 10000 / 1440;
    return s;
}

void stats_line(const TaskStore *store, Output *out) {
    Stats s = summarize(store);
    char buf[MAX_OUT_WIDTH];
    snprintf(buf, sizeof(buf), "STATS n=%d minutes=%d mean=%d util=%d hi=%d lo=%d",
             s.n, s.minutes, s.mean, s.util, s.hi, s.lo);
    out_add(out, buf);
}
