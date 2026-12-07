#include "common.h"

void reg_init(State *state) {
    memset(state, 0, sizeof(*state));
}

bool reg_has_project(const State *state) {
    return state->has_project;
}

void reg_reset(State *state, Project project) {
    reg_init(state);
    state->has_project = true;
    state->project = project;
}

Role *reg_role(State *state, const char *name) {
    for (int i = 0; i < state->role_count; i++) {
        if (strcmp(state->roles[i].name, name) == 0) {
            return &state->roles[i];
        }
    }
    return NULL;
}

Task *reg_task(State *state, const char *tid) {
    for (int i = 0; i < state->task_count; i++) {
        if (strcmp(state->tasks[i].tid, tid) == 0) {
            return &state->tasks[i];
        }
    }
    return NULL;
}

bool reg_add_role(State *state, Role role) {
    if (state->role_count >= PA_MAX_ROLES) {
        return false;
    }
    int position = state->role_count;
    while (position > 0 &&
           strcmp(state->roles[position - 1].name, role.name) > 0) {
        state->roles[position] = state->roles[position - 1];
        position--;
    }
    state->roles[position] = role;
    state->role_count++;
    return true;
}

bool reg_add_task(State *state, Task task) {
    if (state->task_count >= PA_MAX_TASKS) {
        return false;
    }
    state->tasks[state->task_count++] = task;
    return true;
}

void reg_counts(const State *state, Counts *out) {
    out->total = state->task_count;
    out->done = 0;
    out->blocked = 0;
    out->late = 0;
    out->active = 0;
    for (int i = 0; i < state->task_count; i++) {
        const char *status = dom_task_status(state, &state->tasks[i]);
        if (strcmp(status, "done") == 0) {
            out->done++;
        } else if (strcmp(status, "blocked") == 0) {
            out->blocked++;
        } else if (strcmp(status, "late") == 0) {
            out->late++;
        } else {
            out->active++;
        }
    }
}
