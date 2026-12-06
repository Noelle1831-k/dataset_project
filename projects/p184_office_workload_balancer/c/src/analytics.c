#include "app.h"

void summarize(const Store *state, Stats *data) {
    memset(data, 0, sizeof(Stats));
    data->emps = state->emp_count;
    data->tasks = state->task_count;
    for (int index = 0; index < state->task_count; index++) {
        const Task *task = &state->tasks[index];
        if (task->status == TASK_ACTIVE) {
            data->active++;
            data->effort += task->effort;
        } else if (task->status == TASK_DONE) {
            data->done++;
        } else {
            data->pending++;
        }
    }
    for (int index = 0; index < state->emp_count; index++) {
        long long load = emp_load(state, state->emps[index].id);
        if (load > data->max_load) {
            data->max_load = load;
        }
    }
    if (data->active > 0) {
        data->mean = data->effort / data->active;
    }
}

void cmd_stats(const Store *state, char args[][TOKEN_SIZE], int count, Response *response) {
    (void)args;
    if (count != 0) {
        response_error(response, "SYNTAX");
        return;
    }
    Stats data;
    summarize(state, &data);
    char line[RESP_LINE_SIZE];
    snprintf(
        line,
        sizeof(line),
        "STATS EMP=%d TASKS=%d ACTIVE=%d DONE=%d PENDING=%d EFFORT=%lld MEAN=%lld MAX=%lld",
        data.emps,
        data.tasks,
        data.active,
        data.done,
        data.pending,
        data.effort,
        data.mean,
        data.max_load
    );
    response_add(response, line);
}
