#include "common.h"

static int compare_employee_ids(const void *left, const void *right) {
    const Employee *a = *(const Employee *const *)left;
    const Employee *b = *(const Employee *const *)right;
    return strcmp(a->emp_id, b->emp_id);
}

Employee *reg_employee(Registry *registry, const char *emp_id) {
    int index;
    for (index = 0; index < registry->emp_count; ++index) {
        if (strcmp(registry->employees[index].emp_id, emp_id) == 0) {
            return &registry->employees[index];
        }
    }
    return NULL;
}

Task *reg_task(Registry *registry, const char *task_id) {
    int index;
    for (index = 0; index < registry->task_count; ++index) {
        if (strcmp(registry->tasks[index].task_id, task_id) == 0) {
            return &registry->tasks[index];
        }
    }
    return NULL;
}

bool reg_add_employee(Registry *registry, const Employee *employee) {
    if (reg_employee(registry, employee->emp_id) != NULL || registry->emp_count >= MAX_EMPLOYEES) {
        return false;
    }
    registry->employees[registry->emp_count] = *employee;
    registry->emp_count += 1;
    return true;
}

bool reg_add_task(Registry *registry, const Task *task) {
    if (reg_task(registry, task->task_id) != NULL || registry->task_count >= MAX_TASKS ||
        reg_employee(registry, task->emp_id) == NULL) {
        return false;
    }
    registry->tasks[registry->task_count] = *task;
    registry->task_count += 1;
    return true;
}

int64_t reg_load(const Registry *registry, const char *emp_id) {
    return dom_active_effort(registry, emp_id);
}

int reg_counts(const Registry *registry, int64_t *employees, int64_t *tasks, int64_t *open_tasks) {
    int index;
    int64_t open = 0;
    for (index = 0; index < registry->task_count; ++index) {
        if (!registry->tasks[index].done) open += 1;
    }
    *employees = (int64_t)registry->emp_count;
    *tasks = (int64_t)registry->task_count;
    *open_tasks = open;
    return registry->emp_count;
}

int reg_sorted_employees(const Registry *registry, const Employee **items, int capacity) {
    int index;
    int count = registry->emp_count;
    if (count > capacity) count = capacity;
    for (index = 0; index < count; ++index) items[index] = &registry->employees[index];
    qsort((void *)items, (size_t)count, sizeof(items[0]), compare_employee_ids);
    return count;
}

bool reg_remove_task(Registry *registry, const char *task_id) {
    int index;
    for (index = 0; index < registry->task_count; ++index) {
        if (strcmp(registry->tasks[index].task_id, task_id) == 0) {
            memmove(&registry->tasks[index], &registry->tasks[index + 1],
                    (size_t)(registry->task_count - index - 1) * sizeof(Task));
            registry->task_count -= 1;
            return true;
        }
    }
    return false;
}

int reg_remove_employee(Registry *registry, const char *emp_id) {
    int removed = 0;
    int index = 0;
    while (index < registry->emp_count) {
        if (strcmp(registry->employees[index].emp_id, emp_id) == 0) {
            memmove(&registry->employees[index], &registry->employees[index + 1],
                    (size_t)(registry->emp_count - index - 1) * sizeof(Employee));
            registry->emp_count -= 1;
            break;
        }
        index += 1;
    }
    index = 0;
    while (index < registry->task_count) {
        if (strcmp(registry->tasks[index].emp_id, emp_id) == 0) {
            memmove(&registry->tasks[index], &registry->tasks[index + 1],
                    (size_t)(registry->task_count - index - 1) * sizeof(Task));
            registry->task_count -= 1;
            removed += 1;
        } else {
            index += 1;
        }
    }
    return removed;
}
