#include "app.hpp"

namespace pm {

const char *addProject(State &state, const std::string &id, int cost, int deadline, int priority) {
    if (!state.initialized) {
        return "ERR STATE";
    }
    if (state.find(id) != NULL) {
        return "ERR DUP";
    }
    if (!state.slotsFree()) {
        return "ERR RANGE";
    }
    if (state.budgetUsed + cost > state.orgBudget) {
        return "ERR BUDGET";
    }
    pushHistory(state);
    state.projects.push_back(makeProject(id, cost, deadline, priority));
    state.budgetUsed += cost;
    return NULL;
}

const char *allocProject(State &state, const std::string &id, int units) {
    Project *project = state.find(id);
    if (project == NULL) {
        return "ERR NOENT";
    }
    if (project->status == STATUS_DONE) {
        return "ERR LOCKED";
    }
    pushHistory(state);
    project->units = units;
    return NULL;
}

const char *dropProject(State &state, const std::string &id) {
    Project *project = state.find(id);
    if (project == NULL) {
        return "ERR NOENT";
    }
    pushHistory(state);
    project->active = false;
    state.budgetUsed -= project->cost;
    if (state.budgetUsed < 0) {
        state.budgetUsed = 0;
    }
    return NULL;
}

void advanceTicks(State &state, int steps) {
    pushHistory(state);
    int step = 0;
    while (step < steps) {
        state.tick += 1;
        step += 1;
        for (size_t index = 0; index < state.projects.size(); index += 1) {
            Project &project = state.projects[index];
            if (!project.active) {
                continue;
            }
            if (project.status == STATUS_DONE) {
                continue;
            }
            project.progress += project.units * PROGRESS_PER_UNIT;
            if (project.progress > PROGRESS_MAX) {
                project.progress = PROGRESS_MAX;
            }
            project.spent += project.units * SPEND_PER_UNIT;
            if (project.spent > project.cost) {
                project.spent = project.cost;
            }
            project.status = statusOf(project, state.tick);
        }
    }
}

}
