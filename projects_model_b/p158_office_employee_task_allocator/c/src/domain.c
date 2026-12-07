#include "common.h"

const char *dom_state_name(TaskState state) {
    if (state == TASK_ACTIVE) {
        return "ACTIVE";
    }
    if (state == TASK_COMPLETE) {
        return "COMPLETE";
    }
    return "OPEN";
}

Employee dom_make_employee(const char *ident, const char *name, int64_t skill,
                           int64_t capacity) {
    Employee employee;
    (void)memset(&employee, 0, sizeof employee);
    (void)strcpy(employee.ident, ident);
    (void)strcpy(employee.name, name);
    employee.skill = skill;
    employee.capacity = capacity;
    employee.used = true;
    return employee;
}

Task dom_make_task(const char *ident, const char *title, int64_t skill, int64_t effort,
                   int64_t priority) {
    Task task;
    (void)memset(&task, 0, sizeof task);
    (void)strcpy(task.ident, ident);
    (void)strcpy(task.title, title);
    task.skill = skill;
    task.effort = effort;
    task.priority = priority;
    task.state = TASK_OPEN;
    task.used = true;
    return task;
}

bool dom_open(const Task *task) {
    return task->state == TASK_OPEN;
}

bool dom_active(const Task *task) {
    return task->state == TASK_ACTIVE;
}

bool dom_complete(const Task *task) {
    return task->state == TASK_COMPLETE;
}

StatusCode dom_eligibility(const Employee *employee, const Task *task) {
    if (employee->skill < task->skill) {
        return ST_SKILL;
    }
    if (employee->load + task->effort > employee->capacity) {
        return ST_CAPACITY;
    }
    return ST_OK;
}

void dom_bind(Employee *employee, Task *task) {
    (void)strcpy(task->owner, employee->ident);
    task->state = TASK_ACTIVE;
    employee->load += task->effort;
    employee->tasks += 1;
}

void dom_release(Employee *employee, Task *task) {
    task->owner[0] = '\0';
    task->state = TASK_OPEN;
    employee->load -= task->effort;
    if (employee->load < 0) {
        employee->load = 0;
    }
    if (employee->tasks > 0) {
        employee->tasks -= 1;
    }
}

TaskState dom_advance(Task *task, int64_t delta) {
    task->progress += delta;
    if (task->progress > PROGRESS_MAX) {
        task->progress = PROGRESS_MAX;
    }
    if (task->progress >= PROGRESS_MAX) {
        task->state = TASK_COMPLETE;
    }
    return task->state;
}
