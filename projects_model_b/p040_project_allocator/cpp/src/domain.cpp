#include "common.hpp"

using namespace std;

namespace engine {

Project dom_project(i64 budget, i64 deadline) {
    Project project;
    project.budget = budget;
    project.deadline = deadline;
    return project;
}

Role dom_role(const string &name, i64 skill, i64 rate) {
    Role entity;
    entity.name = name;
    entity.skill = skill;
    entity.rate = rate;
    return entity;
}

Task dom_task(const string &tid, const string &role, i64 effort,
              i64 priority, const string &dep) {
    Task entity;
    entity.tid = tid;
    entity.role = role;
    entity.effort = effort;
    entity.priority = priority;
    entity.dep = dep;
    entity.remaining = effort;
    return entity;
}

string dom_task_status(const Task &task, const map<string, Task> &tasks,
                       i64 elapsed, i64 deadline) {
    if (task.done) {
        return "done";
    }
    if (!task.dep.empty()) {
        auto found = tasks.find(task.dep);
        if (found == tasks.end() || !found->second.done) {
            return "blocked";
        }
    }
    if (elapsed >= deadline) {
        return "late";
    }
    return "active";
}

bool dom_dependency_ready(const Task &task, const map<string, Task> &tasks) {
    if (task.dep.empty()) {
        return true;
    }
    auto found = tasks.find(task.dep);
    return found != tasks.end() && found->second.done;
}

bool dom_valid_status(const string &value) {
    return value == "all" || value == "active" || value == "blocked" ||
           value == "done" || value == "late";
}

} // namespace engine
