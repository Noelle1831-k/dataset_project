#include "app.h"

long long urgency_score(const Task *task) {
    long long priority_part = (long long)task->priority * 10000LL;
    long long deadline_part = (long long)task->deadline / 10LL;
    long long duration_part = (long long)task->duration / 2LL;
    return priority_part - deadline_part - duration_part;
}

static int rank_compare(const void *left, const void *right) {
    const Task *first = *(const Task *const *)left;
    const Task *second = *(const Task *const *)right;
    long long first_score = urgency_score(first);
    long long second_score = urgency_score(second);
    if (first_score != second_score) {
        if (first_score > second_score) {
            return -1;
        }
        return 1;
    }
    if (first->deadline != second->deadline) {
        return first->deadline - second->deadline;
    }
    return strcmp(first->id, second->id);
}

void command_rank(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    long long limit_value = 0;
    if (!parse_uint(tokens[1], 1, 500, &limit_value)) {
        printf("ERR ARG\n");
        return;
    }
    int pending_count = 0;
    Task **tasks = pending_tasks(state, &pending_count);
    if (pending_count > 1) {
        qsort(tasks, (size_t)pending_count, sizeof(Task *), rank_compare);
    }
    int limit = (int)limit_value;
    int shown = pending_count < limit ? pending_count : limit;
    printf("RANK %d\n", shown);
    for (int index = 0; index < shown; index += 1) {
        Task *task = tasks[index];
        printf("R %d %s %d %d %d %lld\n", index + 1, task->id,
               task->priority, task->duration, task->deadline,
               urgency_score(task));
    }
    free(tasks);
}
