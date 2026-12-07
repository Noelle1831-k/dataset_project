#include "app.h"

void command_add(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count) {
    if (!valid_add_args(tokens, count)) {
        printf("ERR ARG\n");
        return;
    }
    if (find_task(state, tokens[1]) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (state->count >= CAPACITY) {
        printf("ERR CAPACITY\n");
        return;
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    parse_uint(tokens[3], 1, 5, &priority);
    parse_uint(tokens[4], 1, 1440, &duration);
    parse_uint(tokens[5], 0, 100000, &deadline);
    Task task;
    memset(&task, 0, sizeof(Task));
    strncpy(task.id, tokens[1], sizeof(task.id) - 1);
    strncpy(task.name, tokens[2], sizeof(task.name) - 1);
    task.priority = (int)priority;
    task.duration = (int)duration;
    task.deadline = (int)deadline;
    task.status = 0;
    task.start = -1;
    task.end = -1;
    record_history(state, "ADD");
    insert_task(state, &task);
    printf("OK ADD %s\n", task.id);
}

void command_update(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count) {
    if (count != 5 || !valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    if (!parse_uint(tokens[2], 1, 5, &priority) ||
        !parse_uint(tokens[3], 1, 1440, &duration) ||
        !parse_uint(tokens[4], 0, 100000, &deadline)) {
        printf("ERR ARG\n");
        return;
    }
    Task *task = find_task(state, tokens[1]);
    if (task == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (task->status != 0) {
        printf("ERR STATE\n");
        return;
    }
    record_history(state, "UPDATE");
    task->priority = (int)priority;
    task->duration = (int)duration;
    task->deadline = (int)deadline;
    task->start = -1;
    task->end = -1;
    printf("OK UPDATE %s\n", tokens[1]);
}

void command_delete(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count) {
    if (count != 2 || !valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    if (find_task(state, tokens[1]) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    record_history(state, "DELETE");
    remove_task(state, tokens[1]);
    printf("OK DELETE %s\n", tokens[1]);
}

void command_complete(State *state, char tokens[MAX_TOKENS][TOKEN_MAX],
                      int count) {
    if (count != 2 || !valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    Task *task = find_task(state, tokens[1]);
    if (task == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (task->status != 0) {
        printf("ERR STATE\n");
        return;
    }
    record_history(state, "COMPLETE");
    task->status = 1;
    task->start = -1;
    task->end = -1;
    printf("OK COMPLETE %s\n", tokens[1]);
}

void command_plan(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count) {
    int start = 0;
    int end = 0;
    if (!parse_window(tokens, count, &start, &end)) {
        printf("ERR ARG\n");
        return;
    }
    record_history(state, "PLAN");
    clear_schedule(state);
    int ordered_count = 0;
    Task **ordered = schedule_order(state, &ordered_count);
    int cursor = start;
    int placed = 0;
    int used = 0;
    for (int index = 0; index < ordered_count; index += 1) {
        Task *task = ordered[index];
        int block_end = cursor + task->duration;
        if (block_end > end) {
            continue;
        }
        task->start = cursor;
        task->end = block_end;
        cursor = block_end;
        placed += 1;
        used += task->duration;
    }
    printf("PLAN %d %d\n", placed, used);
    for (int index = 0; index < ordered_count; index += 1) {
        Task *task = ordered[index];
        if (task->start >= 0) {
            printf("SLOT %s %d %d\n", task->id, task->start, task->end);
        }
    }
    free(ordered);
    state->last_start = start;
    state->last_end = end;
    state->last_used = used;
    state->has_plan = true;
}
