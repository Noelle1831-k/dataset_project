#include "common.h"

Project dom_project(int64_t budget, int64_t deadline) {
    Project project;
    project.budget = budget;
    project.deadline = deadline;
    project.elapsed = 0;
    project.spent = 0;
    return project;
}

Role dom_role(const char *name, int64_t skill, int64_t rate) {
    Role role;
    memset(&role, 0, sizeof(role));
    strcpy(role.name, name);
    role.skill = skill;
    role.rate = rate;
    return role;
}

Task dom_task(const char *tid, const char *role, int64_t effort,
              int64_t priority, const char *dep) {
    Task task;
    memset(&task, 0, sizeof(task));
    strcpy(task.tid, tid);
    strcpy(task.role, role);
    strcpy(task.dep, dep);
    task.effort = effort;
    task.priority = priority;
    task.remaining = effort;
    task.done = false;
    task.done_at = -1;
    return task;
}

const char *dom_task_status(const State *state, const Task *task) {
    if (task->done) {
        return "done";
    }
    if (task->dep[0] != '\0') {
        const Task *dep = reg_task((State *)state, task->dep);
        if (dep == NULL || !dep->done) {
            return "blocked";
        }
    }
    if (state->project.elapsed >= state->project.deadline) {
        return "late";
    }
    return "active";
}

bool dom_dependency_ready(const State *state, const Task *task) {
    if (task->dep[0] == '\0') {
        return true;
    }
    Task *dep = reg_task((State *)state, task->dep);
    return dep != NULL && dep->done;
}

bool dom_valid_status(const char *value) {
    return strcmp(value, "all") == 0 || strcmp(value, "active") == 0 ||
           strcmp(value, "blocked") == 0 || strcmp(value, "done") == 0 ||
           strcmp(value, "late") == 0;
}
