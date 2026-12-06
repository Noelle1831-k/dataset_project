#include "app.h"

void cmd_add(Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    Employee record;
    char error[16];
    if (!validate_employee_args(args, count, &record, error)) {
        response_error(response, error);
        return;
    }
    if (find_emp(state, record.id) >= 0) {
        response_error(response, "DUP_EMP");
        return;
    }
    record_emp_add(state, &record);
    insert_emp(state, &record);
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "OK EMP %d", record.id);
    response_add(response, line);
}

void cmd_task(Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    Task record;
    char error[16];
    if (!validate_task_args(args, count, &record, error)) {
        response_error(response, error);
        return;
    }
    if (find_task(state, record.id) >= 0) {
        response_error(response, "DUP_TASK");
        return;
    }
    record_task_add(state, &record);
    insert_task(state, &record);
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "OK TASK %d PENDING", record.id);
    response_add(response, line);
}

void cmd_set(Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    if (count != 2) {
        response_error(response, "SYNTAX");
        return;
    }
    int task_id = 0;
    int emp_id = 0;
    if (!parse_int(args[0], 1, 1000000, &task_id) ||
        !parse_int(args[1], 1, 1000000, &emp_id)) {
        response_error(response, "ARG");
        return;
    }
    int task_index = find_task(state, task_id);
    if (task_index < 0) {
        response_error(response, "NO_TASK");
        return;
    }
    Task *task = &state->tasks[task_index];
    if (task->status == TASK_DONE) {
        response_error(response, "BAD_STATE");
        return;
    }
    int emp_index = find_emp(state, emp_id);
    if (emp_index < 0) {
        response_error(response, "NO_EMP");
        return;
    }
    Employee *emp = &state->emps[emp_index];
    if (strcmp(emp->skill, task->skill) != 0) {
        response_error(response, "SKILL");
        return;
    }
    long long load = emp_load(state, emp_id);
    int unchanged = task->status == TASK_ACTIVE && task->emp == emp_id;
    if (!unchanged && load + task->effort > emp->capacity) {
        response_error(response, "CAPACITY");
        return;
    }
    record_task_change(state, task);
    task->emp = emp_id;
    task->status = TASK_ACTIVE;
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "OK TASK %d EMP %d", task_id, emp_id);
    response_add(response, line);
}

void cmd_auto(Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    int task_id = 0;
    char error[16];
    if (!parse_task_id(args, count, &task_id, error)) {
        response_error(response, error);
        return;
    }
    int task_index = find_task(state, task_id);
    if (task_index < 0) {
        response_error(response, "NO_TASK");
        return;
    }
    Task *task = &state->tasks[task_index];
    if (task->status != TASK_PENDING) {
        response_error(response, "BAD_STATE");
        return;
    }
    int candidates[MAX_EMPLOYEES];
    int candidate_count = skill_candidates(state, task, candidates);
    if (candidate_count == 0) {
        response_error(response, "NOMATCH");
        return;
    }
    int best_index = candidates[0];
    for (int i = 1; i < candidate_count; i++) {
        int candidate = candidates[i];
        long long load = emp_load(state, state->emps[candidate].id);
        long long best_load = emp_load(state, state->emps[best_index].id);
        if (load < best_load) {
            best_index = candidate;
        } else if (load == best_load &&
                   state->emps[candidate].id < state->emps[best_index].id) {
            best_index = candidate;
        }
    }
    record_task_change(state, task);
    task->emp = state->emps[best_index].id;
    task->status = TASK_ACTIVE;
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "OK TASK %d EMP %d", task_id, task->emp);
    response_add(response, line);
}

void cmd_done(Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    int task_id = 0;
    char error[16];
    if (!parse_task_id(args, count, &task_id, error)) {
        response_error(response, error);
        return;
    }
    int task_index = find_task(state, task_id);
    if (task_index < 0) {
        response_error(response, "NO_TASK");
        return;
    }
    Task *task = &state->tasks[task_index];
    if (task->status != TASK_ACTIVE) {
        response_error(response, "BAD_STATE");
        return;
    }
    record_task_change(state, task);
    task->status = TASK_DONE;
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "OK TASK %d DONE", task_id);
    response_add(response, line);
}

void cmd_delete(Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    int task_id = 0;
    char error[16];
    if (!parse_task_id(args, count, &task_id, error)) {
        response_error(response, error);
        return;
    }
    int task_index = find_task(state, task_id);
    if (task_index < 0) {
        response_error(response, "NO_TASK");
        return;
    }
    Task task = state->tasks[task_index];
    record_task_delete(state, &task);
    remove_task(state, task_id);
    char line[RESP_LINE_SIZE];
    snprintf(line, sizeof(line), "OK DEL %d", task_id);
    response_add(response, line);
}
