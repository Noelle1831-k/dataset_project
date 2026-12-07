#include "common.h"

bool srch_matches(const State *state, const Task *task, const char *status,
                  const char *role, const char *tid, int64_t min_priority,
                  int64_t effort_min, int64_t effort_max) {
    if (strcmp(status, "all") != 0) {
        const char *current = dom_task_status(state, task);
        if (strcmp(current, status) != 0) {
            return false;
        }
    }
    if (role[0] != '\0' && strcmp(task->role, role) != 0) {
        return false;
    }
    if (tid[0] != '\0' && strcmp(task->tid, tid) != 0) {
        return false;
    }
    if (task->priority < min_priority) {
        return false;
    }
    return task->effort >= effort_min && task->effort <= effort_max;
}

int srch_compare(const State *state, const char *sort_key,
                 const Task *left, const Task *right) {
    if (strcmp(sort_key, "id") == 0) {
        return strcmp(left->tid, right->tid);
    }
    if (strcmp(sort_key, "remaining") == 0) {
        if (left->remaining != right->remaining) {
            return left->remaining > right->remaining ? -1 : 1;
        }
        return strcmp(left->tid, right->tid);
    }
    if (strcmp(sort_key, "status") == 0) {
        int status_cmp = strcmp(dom_task_status(state, left),
                                dom_task_status(state, right));
        if (status_cmp != 0) {
            return status_cmp;
        }
        if (left->priority != right->priority) {
            return left->priority > right->priority ? -1 : 1;
        }
        return strcmp(left->tid, right->tid);
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    return strcmp(left->tid, right->tid);
}

int srch_filter(const State *state, const char *status, const char *role,
                const char *tid, int64_t min_priority, int64_t effort_min,
                int64_t effort_max, const char *sort_key, Task *out) {
    int count = 0;
    for (int i = 0; i < state->task_count; i++) {
        const Task *task = &state->tasks[i];
        if (srch_matches(state, task, status, role, tid, min_priority,
                         effort_min, effort_max)) {
            out[count++] = *task;
        }
    }
    for (int i = 1; i < count; i++) {
        Task key = out[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(state, sort_key, &out[j], &key) > 0) {
            out[j + 1] = out[j];
            j--;
        }
        out[j + 1] = key;
    }
    return count;
}

void srch_print(const State *state, const Task *task) {
    const char *dep = task->dep[0] == '\0' ? "-" : task->dep;
    const char *status = dom_task_status(state, task);
    if (task->done_at >= 0) {
        printf("TASK id=%s role=%s status=%s rem=%lld effort=%lld priority=%lld "
               "dep=%s done_at=%lld\n", task->tid, task->role, status,
               (long long)task->remaining, (long long)task->effort,
               (long long)task->priority, dep, (long long)task->done_at);
    } else {
        printf("TASK id=%s role=%s status=%s rem=%lld effort=%lld priority=%lld "
               "dep=%s done_at=-\n", task->tid, task->role, status,
               (long long)task->remaining, (long long)task->effort,
               (long long)task->priority, dep);
    }
}
