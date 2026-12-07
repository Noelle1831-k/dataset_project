#include "app.h"

long long urgency(const Task *task) {
    return task->priority * 100000 + (task->deadline - task->duration);
}

static int rank_before(const void *left, const void *right) {
    Task *a = ((Task **)left)[0];
    Task *b = ((Task **)right)[0];
    long long first = urgency(a);
    long long second = urgency(b);
    if (first != second) {
        return first > second ? -1 : 1;
    }
    if (a->deadline != b->deadline) {
        return a->deadline < b->deadline ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_pending(Store *st, long long want, RankRow *rows, int max_rows) {
    Task *pending[MAX_TASKS];
    int total = 0;
    for (int i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].start < 0) {
            pending[total] = &st->tasks[i];
            total += 1;
        }
    }
    qsort(pending, (size_t)total, sizeof(Task *), rank_before);
    long long limit = want;
    if (limit > (long long)total) {
        limit = (long long)total;
    }
    int count = 0;
    for (long long i = 0; i < limit; i += 1) {
        if (count >= max_rows) {
            break;
        }
        rows[count].pos = (int)(i + 1);
        rows[count].task = pending[i];
        rows[count].score = urgency(pending[i]);
        count += 1;
    }
    return count;
}

long long find_earliest_slot(Store *st, const Task *task) {
    long long latest = st->close_min - task->duration;
    long long deadline_bound = task->deadline - task->duration;
    if (deadline_bound < latest) {
        latest = deadline_bound;
    }
    if (latest < st->open_min) {
        return -1;
    }
    long long cursor = st->open_min;
    while (cursor <= latest) {
        if (slot_free(st, cursor, cursor + task->duration, task->id)) {
            return cursor;
        }
        long long jump = blocked_end(st, cursor, cursor + task->duration, task->id);
        if (jump <= cursor) {
            cursor += 1;
            continue;
        }
        cursor = jump;
    }
    return -1;
}
