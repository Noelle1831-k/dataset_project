#include "app.h"

void init_store(Store *state) {
    memset(state, 0, sizeof(Store));
}

int find_emp(const Store *state, int emp_id) {
    int index = 0;
    while (index < state->emp_count) {
        if (state->emps[index].id == emp_id) {
            return index;
        }
        index++;
    }
    return -1;
}

int find_task(const Store *state, int task_id) {
    for (int index = 0; index < state->task_count; index++) {
        if (state->tasks[index].id == task_id) {
            return index;
        }
    }
    return -1;
}

long long emp_load(const Store *state, int emp_id) {
    long long total = 0;
    for (int index = 0; index < state->task_count; index++) {
        const Task *task = &state->tasks[index];
        if (task->status == TASK_ACTIVE && task->emp == emp_id) {
            total += task->effort;
        }
    }
    return total;
}

int active_task_count(const Store *state, int emp_id) {
    int count = 0;
    for (int index = 0; index < state->task_count; index++) {
        const Task *task = &state->tasks[index];
        if (task->status == TASK_ACTIVE && task->emp == emp_id) {
            count++;
        }
    }
    return count;
}

void insert_emp(Store *state, const Employee *emp) {
    if (state->emp_count >= MAX_EMPLOYEES) {
        return;
    }
    int position = state->emp_count;
    while (position > 0 && state->emps[position - 1].id > emp->id) {
        state->emps[position] = state->emps[position - 1];
        position--;
    }
    state->emps[position] = *emp;
    state->emp_count++;
}

void insert_task(Store *state, const Task *task) {
    if (state->task_count >= MAX_TASKS) {
        return;
    }
    int position = state->task_count;
    while (position > 0 && state->tasks[position - 1].id > task->id) {
        state->tasks[position] = state->tasks[position - 1];
        position--;
    }
    state->tasks[position] = *task;
    state->task_count++;
}

int remove_emp(Store *state, int emp_id) {
    int index = find_emp(state, emp_id);
    if (index < 0) {
        return 0;
    }
    for (int i = index; i + 1 < state->emp_count; i++) {
        state->emps[i] = state->emps[i + 1];
    }
    state->emp_count--;
    return 1;
}

int remove_task(Store *state, int task_id) {
    int index = find_task(state, task_id);
    if (index < 0) {
        return 0;
    }
    for (int i = index; i + 1 < state->task_count; i++) {
        state->tasks[i] = state->tasks[i + 1];
    }
    state->task_count--;
    return 1;
}

void push_history(Store *state, const UndoRecord *record) {
    if (state->history_count >= MAX_HISTORY) {
        for (int i = 1; i < state->history_count; i++) {
            state->history[i - 1] = state->history[i];
        }
        state->history_count--;
    }
    state->history[state->history_count] = *record;
    state->history_count++;
}

void copy_task(const Task *source, Task *target) {
    *target = *source;
}

const char *task_status_name(int status) {
    if (status == TASK_ACTIVE) {
        return "active";
    }
    if (status == TASK_DONE) {
        return "done";
    }
    return "pending";
}

void response_clear(Response *response) {
    response->count = 0;
}

void response_add(Response *response, const char *line) {
    if (response->count >= RESP_MAX_LINES) {
        return;
    }
    snprintf(response->lines[response->count], RESP_LINE_SIZE, "%s", line);
    response->count++;
}

void response_error(Response *response, const char *code) {
    snprintf(response->lines[0], RESP_LINE_SIZE, "ERR %s", code);
    response->count = 1;
}
