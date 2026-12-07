#include "app.h"

long long score_task(const Task *task) {
    long long base = task->prio * 1000;
    long long slack = 0;
    long long bonus = 0;
    if (task->status == STATUS_DONE) {
        base -= 500;
    }
    slack = 500 - task->deadline / 2;
    if (slack < 0) {
        slack = 0;
    }
    bonus = 200 - task->dur / 50;
    return base + slack + bonus;
}

static bool rank_before(const Task *left, const Task *right) {
    long long left_score = score_task(left);
    long long right_score = score_task(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->prio != right->prio) {
        return left->prio > right->prio;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    return strcmp(left->id, right->id) < 0;
}

int ranked_tasks(const Store *state, long long limit, Task *out, int cap) {
    int n = 0;
    int i = 0;
    int j = 0;
    Task key;
    if (state->count < cap) {
        n = state->count;
    } else {
        n = cap;
    }
    for (i = 0; i < n; i += 1) {
        out[i] = state->tasks[i];
    }
    for (i = 1; i < n; i += 1) {
        key = out[i];
        j = i - 1;
        while (j >= 0 && rank_before(&key, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    if (limit < (long long)n) {
        n = (int)limit;
    }
    return n;
}
