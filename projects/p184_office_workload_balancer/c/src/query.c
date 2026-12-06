#include "app.h"

void filter_tasks(const Store *state, const char *status, int *indices, int *count) {
    *count = 0;
    for (int index = 0; index < state->task_count; index++) {
        const Task *task = &state->tasks[index];
        int match = strcmp(status, "ALL") == 0;
        if (strcmp(status, "ACTIVE") == 0 && task->status == TASK_ACTIVE) {
            match = 1;
        }
        if (strcmp(status, "PENDING") == 0 && task->status == TASK_PENDING) {
            match = 1;
        }
        if (strcmp(status, "DONE") == 0 && task->status == TASK_DONE) {
            match = 1;
        }
        if (match) {
            indices[*count] = index;
            (*count)++;
        }
    }
}

int is_eligible(const Store *state, const Employee *emp, const Task *task) {
    if (strcmp(emp->skill, task->skill) != 0) {
        return 0;
    }
    long long future_load = emp_load(state, emp->id) + task->effort;
    return future_load <= emp->capacity;
}

int skill_candidates(const Store *state, const Task *task, int *indices) {
    int count = 0;
    for (int index = 0; index < state->emp_count; index++) {
        if (is_eligible(state, &state->emps[index], task)) {
            indices[count] = index;
            count++;
        }
    }
    return count;
}

void cmd_list(const Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    if (count != 1) {
        response_error(response, "SYNTAX");
        return;
    }
    const char *status = args[0];
    if (strcmp(status, "ALL") != 0 && strcmp(status, "ACTIVE") != 0 &&
        strcmp(status, "PENDING") != 0 && strcmp(status, "DONE") != 0) {
        response_error(response, "ARG");
        return;
    }
    int indices[MAX_TASKS];
    int selected = 0;
    filter_tasks(state, status, indices, &selected);
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "LIST %s", status);
    response_add(response, line);
    for (int i = 0; i < selected; i++) {
        const Task *task = &state->tasks[indices[i]];
        snprintf(
            line,
            sizeof(line),
            "TASK %d %s %s %d %d %s %d",
            task->id,
            task->project,
            task->skill,
            task->effort,
            task->priority,
            task_status_name(task->status),
            task->emp
        );
        response_add(response, line);
    }
    snprintf(line, sizeof(line), "END %d", selected);
    response_add(response, line);
}
