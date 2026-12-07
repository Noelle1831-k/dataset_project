#include "app.h"

void task_row(const Task *task, char *out, int cap) {
    snprintf(out, (size_t)cap, "T %s %d %d %d %d %d %s %s", task->id, task->prio, task->dur, task->start, task->deadline, task->progress, status_of(task), task->tag);
}

bool select_tasks(const Store *store, char tokens[][TOKEN_LEN], int nargs, Task *out, int cap, int *out_count, const char **err) {
    *out_count = 0;
    if (nargs == 0) {
        *err = "ERR ARG";
        return false;
    }
    const char *mode = tokens[0];
    if (strcmp(mode, "ALL") != 0 && strcmp(mode, "OPEN") != 0 && strcmp(mode, "DONE") != 0 && strcmp(mode, "TAG") != 0 && strcmp(mode, "WIN") != 0) {
        *err = "ERR FIELD";
        return false;
    }
    Task tasks[MAX_TASKS];
    int total = sorted_tasks(store, tasks, MAX_TASKS);
    if (strcmp(mode, "ALL") == 0) {
        if (nargs != 1) {
            *err = "ERR ARG";
            return false;
        }
        int index = 0;
        while (index < total && *out_count < cap) {
            out[*out_count] = tasks[index];
            *out_count += 1;
            index += 1;
        }
        return true;
    }
    if (strcmp(mode, "OPEN") == 0 || strcmp(mode, "DONE") == 0) {
        if (nargs != 1) {
            *err = "ERR ARG";
            return false;
        }
        const char *wanted = strcmp(mode, "OPEN") == 0 ? "open" : "done";
        int index = 0;
        while (index < total) {
            if (strcmp(status_of(&tasks[index]), wanted) == 0 && *out_count < cap) {
                out[*out_count] = tasks[index];
                *out_count += 1;
            }
            index += 1;
        }
        return true;
    }
    if (strcmp(mode, "TAG") == 0) {
        if (nargs != 2) {
            *err = "ERR ARG";
            return false;
        }
        int index = 0;
        while (index < total) {
            if (strcmp(tasks[index].tag, tokens[1]) == 0 && *out_count < cap) {
                out[*out_count] = tasks[index];
                *out_count += 1;
            }
            index += 1;
        }
        return true;
    }
    if (nargs != 3) {
        *err = "ERR ARG";
        return false;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(tokens[1], &low) || !parse_int(tokens[2], &high)) {
        *err = "ERR SYNTAX";
        return false;
    }
    if (low < 0 || high > 200000 || low >= high) {
        *err = "ERR RANGE";
        return false;
    }
    int index = 0;
    while (index < total) {
        if (tasks[index].start < high && tasks[index].deadline > low && *out_count < cap) {
            out[*out_count] = tasks[index];
            *out_count += 1;
        }
        index += 1;
    }
    return true;
}
