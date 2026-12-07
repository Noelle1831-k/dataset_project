#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::has_project() const {
    return state.has_project;
}

void Registry::reset(const Project &project) {
    state = State{};
    state.has_project = true;
    state.project = project;
}

void Registry::replace(const State &next) {
    state = next;
}

Role *Registry::role(const string &name) {
    auto found = state.roles.find(name);
    return found == state.roles.end() ? nullptr : &found->second;
}

Task *Registry::task(const string &tid) {
    auto found = state.tasks.find(tid);
    return found == state.tasks.end() ? nullptr : &found->second;
}

void Registry::add_role(const Role &entity) {
    state.roles[entity.name] = entity;
}

void Registry::add_task(const Task &entity) {
    state.tasks[entity.tid] = entity;
}

Counts Registry::counts() const {
    Counts result;
    result.total = static_cast<i64>(state.tasks.size());
    for (const auto &entry : state.tasks) {
        const Task &task = entry.second;
        string status = dom_task_status(task, state.tasks, state.project.elapsed,
                                        state.project.deadline);
        if (status == "done") {
            result.done += 1;
        } else if (status == "blocked") {
            result.blocked += 1;
        } else if (status == "late") {
            result.late += 1;
        } else {
            result.active += 1;
        }
    }
    return result;
}

} // namespace engine
