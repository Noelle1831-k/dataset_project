#include "app.h"

void state_init(State *state) {
    memset(state, 0, sizeof(State));
    state->org_budget = 0;
    state->tick = 0;
    state->budget_used = 0;
    state->initialized = 0;
    state->project_count = 0;
    state->history_count = 0;
}

void state_reset(State *state, int budget) {
    state->org_budget = budget;
    state->tick = 0;
    state->budget_used = 0;
    state->initialized = 1;
    state->project_count = 0;
    state->history_count = 0;
}

void make_project(Project *project, const char *id, int cost, int deadline, int priority) {
    memset(project, 0, sizeof(Project));
    strncpy(project->id, id, PM_ID_MAX_LEN);
    project->id[PM_ID_MAX_LEN] = '\0';
    project->cost = cost;
    project->deadline = deadline;
    project->priority = priority;
    project->units = 0;
    project->progress = 0;
    project->spent = 0;
    project->status = PM_STATUS_ACTIVE;
    project->active = 1;
}

Project *state_find(State *state, const char *id) {
    int index = 0;
    while (index < state->project_count) {
        Project *project = &state->projects[index];
        if (project->active && strcmp(project->id, id) == 0) {
            return project;
        }
        index += 1;
    }
    return NULL;
}

int state_live_count(const State *state) {
    int count = 0;
    int index = 0;
    while (index < state->project_count) {
        if (state->projects[index].active) {
            count += 1;
        }
        index += 1;
    }
    return count;
}

int state_slots_free(const State *state) {
    if (state->project_count >= PM_MAX_PROJECTS) {
        return 0;
    }
    return 1;
}
