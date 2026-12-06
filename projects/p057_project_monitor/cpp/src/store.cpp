#include "app.hpp"

namespace pm {

Project makeProject(const std::string &id, int cost, int deadline, int priority) {
    Project project;
    project.id = id;
    project.cost = cost;
    project.deadline = deadline;
    project.priority = priority;
    project.units = 0;
    project.progress = 0;
    project.spent = 0;
    project.status = STATUS_ACTIVE;
    project.active = true;
    return project;
}

State::State() {
    orgBudget = 0;
    tick = 0;
    budgetUsed = 0;
    initialized = false;
    projects.clear();
    history.clear();
}

void State::reset(int budget) {
    orgBudget = budget;
    tick = 0;
    budgetUsed = 0;
    initialized = true;
    projects.clear();
    history.clear();
}

Project *State::find(const std::string &id) {
    for (size_t index = 0; index < projects.size(); index += 1) {
        if (!projects[index].active) {
            continue;
        }
        if (projects[index].id == id) {
            return &projects[index];
        }
    }
    return NULL;
}

int State::liveCount() const {
    int count = 0;
    for (size_t index = 0; index < projects.size(); index += 1) {
        if (projects[index].active) {
            count += 1;
        }
    }
    return count;
}

bool State::slotsFree() const {
    return static_cast<int>(projects.size()) < MAX_PROJECTS;
}

}
