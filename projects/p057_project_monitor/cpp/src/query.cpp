#include "app.hpp"

namespace pm {

int statusOf(const Project &project, int tick) {
    if (project.progress >= PROGRESS_MAX) {
        return STATUS_DONE;
    }
    if (tick > project.deadline) {
        return STATUS_LATE;
    }
    return STATUS_ACTIVE;
}

const char *statusName(int code) {
    if (code == STATUS_DONE) {
        return "DONE";
    }
    if (code == STATUS_LATE) {
        return "LATE";
    }
    return "ACTIVE";
}

std::vector<Project *> liveProjects(State &state) {
    std::vector<Project *> rows;
    for (size_t index = 0; index < state.projects.size(); index += 1) {
        if (state.projects[index].active) {
            rows.push_back(&state.projects[index]);
        }
    }
    return rows;
}

void statusCounts(const State &state, int &active, int &done, int &late) {
    active = 0;
    done = 0;
    late = 0;
    for (size_t index = 0; index < state.projects.size(); index += 1) {
        const Project &project = state.projects[index];
        if (!project.active) {
            continue;
        }
        if (project.status == STATUS_DONE) {
            done += 1;
        } else if (project.status == STATUS_LATE) {
            late += 1;
        } else {
            active += 1;
        }
    }
}

int progressTotal(const State &state) {
    int total = 0;
    for (size_t index = 0; index < state.projects.size(); index += 1) {
        if (state.projects[index].active) {
            total += state.projects[index].progress;
        }
    }
    return total;
}

int spentTotal(const State &state) {
    int total = 0;
    for (size_t index = 0; index < state.projects.size(); index += 1) {
        if (state.projects[index].active) {
            total += state.projects[index].spent;
        }
    }
    return total;
}

int budgetLeft(const State &state) {
    int remaining = state.orgBudget - state.budgetUsed;
    if (remaining < 0) {
        return 0;
    }
    return remaining;
}

}
