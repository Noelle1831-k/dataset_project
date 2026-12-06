#include "app.h"

const char *add_project(State *state, const char *id, int cost, int deadline, int priority) {
    Project *project;
    if (!state->initialized) {
        return "ERR STATE";
    }
    if (state_find(state, id) != NULL) {
        return "ERR DUP";
    }
    if (!state_slots_free(state)) {
        return "ERR RANGE";
    }
    if (state->budget_used + cost > state->org_budget) {
        return "ERR BUDGET";
    }
    history_push(state);
    project = &state->projects[state->project_count];
    make_project(project, id, cost, deadline, priority);
    state->project_count += 1;
    state->budget_used += cost;
    return NULL;
}

const char *alloc_project(State *state, const char *id, int units) {
    Project *project = state_find(state, id);
    if (project == NULL) {
        return "ERR NOENT";
    }
    if (project->status == PM_STATUS_DONE) {
        return "ERR LOCKED";
    }
    history_push(state);
    project->units = units;
    return NULL;
}

const char *drop_project(State *state, const char *id) {
    Project *project = state_find(state, id);
    if (project == NULL) {
        return "ERR NOENT";
    }
    history_push(state);
    project->active = 0;
    state->budget_used -= project->cost;
    if (state->budget_used < 0) {
        state->budget_used = 0;
    }
    return NULL;
}

void advance_ticks(State *state, int steps) {
    int step = 0;
    history_push(state);
    while (step < steps) {
        int index = 0;
        state->tick += 1;
        step += 1;
        while (index < state->project_count) {
            Project *project = &state->projects[index];
            index += 1;
            if (!project->active) {
                continue;
            }
            if (project->status == PM_STATUS_DONE) {
                continue;
            }
            project->progress += project->units * PM_PROGRESS_PER_UNIT;
            if (project->progress > PM_PROGRESS_MAX) {
                project->progress = PM_PROGRESS_MAX;
            }
            project->spent += project->units * PM_SPEND_PER_UNIT;
            if (project->spent > project->cost) {
                project->spent = project->cost;
            }
            project->status = status_of(project, state->tick);
        }
    }
}
