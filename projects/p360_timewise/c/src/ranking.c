#include "app.h"

int score_of(const Task *task) {
    return task->priority * 10000 - task->deadline;
}

static int rank_better(const Task *left, const Task *right) {
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return left->id < right->id;
}

static int plan_better(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    return left->id < right->id;
}

static void sort_tasks(Task *tasks, int count, int plan_order) {
    for (int outer = 1; outer < count; outer++) {
        Task key = tasks[outer];
        int inner = outer - 1;
        while (inner >= 0) {
            int before = plan_order ? plan_better(&tasks[inner], &key) : rank_better(&tasks[inner], &key);
            if (before) {
                break;
            }
            tasks[inner + 1] = tasks[inner];
            inner--;
        }
        tasks[inner + 1] = key;
    }
}

int ranked_tasks(Store *db, int limit, Task *out) {
    int count = 0;
    for (int index = 0; index < db->count; index++) {
        out[count] = db->items[index];
        count += 1;
    }
    sort_tasks(out, count, 0);
    if (limit < count) {
        return limit;
    }
    return count;
}

int candidate_tasks(Store *db, Task *out) {
    int count = 0;
    for (int index = 0; index < db->count; index++) {
        Task *task = &db->items[index];
        if (task->done) {
            continue;
        }
        out[count] = *task;
        count += 1;
    }
    sort_tasks(out, count, 1);
    return count;
}

void handle_rank(Store *db, char tokens[][TOKEN_LEN], int count) {
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    int limit = 0;
    if (!parse_int(tokens[0], &limit) || !in_range(limit, 1, 1000000)) {
        printf("ERR ARG\n");
        return;
    }
    Task tasks[MAX_TASKS];
    int total = ranked_tasks(db, limit, tasks);
    printf("RANK %d\n", total);
    for (int index = 0; index < total; index++) {
        Task *task = &tasks[index];
        printf("ITEM %d %d %d %d %d %d %s\n", index + 1, task->id, task->priority, task->duration,
               task->deadline, score_of(task), task->title);
    }
}

void handle_plan(Store *db, char tokens[][TOKEN_LEN], int count) {
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    int capacity = 0;
    if (!parse_int(tokens[0], &capacity) || !in_range(capacity, 0, 100000)) {
        printf("ERR ARG\n");
        return;
    }
    Task candidates[MAX_TASKS];
    int total = candidate_tasks(db, candidates);
    Task scheduled[MAX_TASKS];
    int placed = 0;
    int used = 0;
    int skipped = 0;
    for (int index = 0; index < total; index++) {
        Task *task = &candidates[index];
        if (used + task->duration <= capacity) {
            used += task->duration;
            scheduled[placed] = *task;
            placed += 1;
        } else {
            skipped += 1;
        }
    }
    printf("PLAN %d %d %d\n", placed, used, skipped);
    for (int index = 0; index < placed; index++) {
        Task *task = &scheduled[index];
        printf("ITEM %d %d %d %d %s\n", task->id, task->priority, task->duration, task->deadline, task->title);
    }
}
