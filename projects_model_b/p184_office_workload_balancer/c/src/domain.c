#include "common.h"

void dom_make_employee(Employee *employee, const char *emp_id, const char *name,
                       int64_t capacity, int64_t skill) {
    memset(employee, 0, sizeof(*employee));
    snprintf(employee->emp_id, sizeof(employee->emp_id), "%s", emp_id);
    snprintf(employee->name, sizeof(employee->name), "%s", name);
    employee->capacity = capacity;
    employee->skill = skill;
}

void dom_make_task(Task *task, const char *task_id, const char *emp_id,
                   int64_t effort, int64_t priority) {
    memset(task, 0, sizeof(*task));
    snprintf(task->task_id, sizeof(task->task_id), "%s", task_id);
    snprintf(task->emp_id, sizeof(task->emp_id), "%s", emp_id);
    task->effort = effort;
    task->priority = priority;
    task->done = 0;
}

bool dom_has_room(const Employee *employee, int64_t current_load, int64_t effort) {
    return current_load + effort <= employee->capacity;
}

int64_t dom_active_effort(const Registry *registry, const char *emp_id) {
    int64_t total = 0;
    int index;
    for (index = 0; index < registry->task_count; ++index) {
        const Task *task = &registry->tasks[index];
        if (!task->done && strcmp(task->emp_id, emp_id) == 0) total += task->effort;
    }
    return total;
}

int64_t dom_utilization(int64_t load, int64_t capacity) {
    if (capacity <= 0) return 0;
    return (load * 10000) / capacity;
}
