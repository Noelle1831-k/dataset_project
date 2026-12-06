#include "app.h"

int status_of(const Project *project, int tick) {
    if (project->progress >= PM_PROGRESS_MAX) {
        return PM_STATUS_DONE;
    }
    if (tick > project->deadline) {
        return PM_STATUS_LATE;
    }
    return PM_STATUS_ACTIVE;
}

const char *status_name(int code) {
    if (code == PM_STATUS_DONE) {
        return "DONE";
    }
    if (code == PM_STATUS_LATE) {
        return "LATE";
    }
    return "ACTIVE";
}

void status_counts(const State *state, int *active, int *done, int *late) {
    int index = 0;
    *active = 0;
    *done = 0;
    *late = 0;
    while (index < state->project_count) {
        const Project *project = &state->projects[index];
        index += 1;
        if (!project->active) {
            continue;
        }
        if (project->status == PM_STATUS_DONE) {
            *done += 1;
        } else if (project->status == PM_STATUS_LATE) {
            *late += 1;
        } else {
            *active += 1;
        }
    }
}

int progress_total(const State *state) {
    int total = 0;
    int index = 0;
    while (index < state->project_count) {
        if (state->projects[index].active) {
            total += state->projects[index].progress;
        }
        index += 1;
    }
    return total;
}

int spent_total(const State *state) {
    int total = 0;
    int index = 0;
    while (index < state->project_count) {
        if (state->projects[index].active) {
            total += state->projects[index].spent;
        }
        index += 1;
    }
    return total;
}

int budget_left(const State *state) {
    int remaining = state->org_budget - state->budget_used;
    if (remaining < 0) {
        return 0;
    }
    return remaining;
}
