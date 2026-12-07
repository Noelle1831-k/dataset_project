#include "app.h"

void init_store(Store *st) {
    st->task_count = 0;
    st->break_count = 0;
    st->open_min = 540;
    st->close_min = 1020;
    st->history_count = 0;
}

int find_index(Store *st, const char *id) {
    for (int i = 0; i < st->task_count; i += 1) {
        if (strcmp(st->tasks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Task *find_task(Store *st, const char *id) {
    int index = find_index(st, id);
    if (index < 0) {
        return NULL;
    }
    return &st->tasks[index];
}

bool break_overlap(Store *st, long long start, long long end) {
    for (int i = 0; i < st->break_count; i += 1) {
        if (start < st->breaks[i].end && st->breaks[i].start < end) {
            return true;
        }
    }
    return false;
}

bool slot_free(Store *st, long long start, long long end, const char *ignore_id) {
    if (break_overlap(st, start, end)) {
        return false;
    }
    for (int i = 0; i < st->task_count; i += 1) {
        Task *task = &st->tasks[i];
        if (task->start < 0) {
            continue;
        }
        if (ignore_id != NULL && strcmp(task->id, ignore_id) == 0) {
            continue;
        }
        if (start < task->start + task->duration && task->start < end) {
            return false;
        }
    }
    return true;
}

long long blocked_end(Store *st, long long start, long long end, const char *ignore_id) {
    long long jump = -1;
    for (int i = 0; i < st->break_count; i += 1) {
        if (start < st->breaks[i].end && st->breaks[i].start < end) {
            if (st->breaks[i].end > jump) {
                jump = st->breaks[i].end;
            }
        }
    }
    for (int i = 0; i < st->task_count; i += 1) {
        Task *task = &st->tasks[i];
        if (task->start < 0) {
            continue;
        }
        if (ignore_id != NULL && strcmp(task->id, ignore_id) == 0) {
            continue;
        }
        if (start < task->start + task->duration && task->start < end) {
            long long stop = task->start + task->duration;
            if (stop > jump) {
                jump = stop;
            }
        }
    }
    return jump;
}

long long usable_capacity(Store *st) {
    long long span = st->close_min - st->open_min;
    long long consumed = 0;
    for (int i = 0; i < st->break_count; i += 1) {
        consumed += st->breaks[i].end - st->breaks[i].start;
    }
    return span - consumed;
}

bool breaks_outside(Store *st, long long open_min, long long close_min) {
    for (int i = 0; i < st->break_count; i += 1) {
        if (st->breaks[i].start < open_min || st->breaks[i].end > close_min) {
            return true;
        }
    }
    return false;
}

bool placements_outside(Store *st, long long open_min, long long close_min) {
    for (int i = 0; i < st->task_count; i += 1) {
        Task *task = &st->tasks[i];
        if (task->start < 0) {
            continue;
        }
        if (task->start < open_min || task->start + task->duration > close_min) {
            return true;
        }
    }
    return false;
}
