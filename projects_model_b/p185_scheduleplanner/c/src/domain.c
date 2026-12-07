#include "common.h"

static StatusCode dom_check_range(int64_t value, int64_t low, int64_t high) {
    if (value < low || value > high) {
        return ST_DOMAIN;
    }
    return ST_OK;
}

int64_t dom_score(const Task *task) {
    int64_t bonus = task->effort < 120 ? task->effort : 120;
    return task->priority * 1000 + (31 - task->deadline) * 50 + bonus;
}

StatusCode dom_make_task(const char *id, int64_t priority, int64_t effort,
                         int64_t deadline, const char *category, Task *out) {
    StatusCode status;
    if (!lex_name_ok(id) || !lex_name_ok(category)) {
        return ST_TYPE;
    }
    status = dom_check_range(priority, 1, 5);
    if (status != ST_OK) {
        return status;
    }
    status = dom_check_range(effort, 1, 600);
    if (status != ST_OK) {
        return status;
    }
    status = dom_check_range(deadline, 1, 30);
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->category, category);
    out->priority = priority;
    out->effort = effort;
    out->deadline = deadline;
    return ST_OK;
}

StatusCode dom_from_args(const Args *args, Task *out) {
    const char *id = args_get(args, "id");
    const char *category = args_get(args, "category");
    int64_t priority;
    int64_t effort;
    int64_t deadline;
    StatusCode status;
    if (id == NULL || category == NULL) {
        return ST_ARG;
    }
    status = lex_decode_int(args, "priority", true, &priority, NULL);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(args, "effort", true, &effort, NULL);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(args, "deadline", true, &deadline, NULL);
    if (status != ST_OK) {
        return status;
    }
    return dom_make_task(id, priority, effort, deadline, category, out);
}

StatusCode dom_changed_task(const Task *task, const Args *args, Task *out) {
    int64_t priority = task->priority;
    int64_t effort = task->effort;
    int64_t deadline = task->deadline;
    const char *category = task->category;
    StatusCode status;
    if (args_has(args, "priority")) {
        status = lex_decode_int(args, "priority", true, &priority, NULL);
        if (status != ST_OK) {
            return status;
        }
    }
    if (args_has(args, "effort")) {
        status = lex_decode_int(args, "effort", true, &effort, NULL);
        if (status != ST_OK) {
            return status;
        }
    }
    if (args_has(args, "deadline")) {
        status = lex_decode_int(args, "deadline", true, &deadline, NULL);
        if (status != ST_OK) {
            return status;
        }
    }
    if (args_has(args, "category")) {
        category = args_get(args, "category");
    }
    return dom_make_task(task->id, priority, effort, deadline, category, out);
}
