#include "common.h"

static int cmp_emp_ident(const void *left, const void *right) {
    Employee *const *a = (Employee *const *)left;
    Employee *const *b = (Employee *const *)right;
    int diff = strcmp((*a)->ident, (*b)->ident);
    return diff < 0 ? -1 : (diff > 0 ? 1 : 0);
}

static int cmp_task_ident(const void *left, const void *right) {
    Task *const *a = (Task *const *)left;
    Task *const *b = (Task *const *)right;
    int diff = strcmp((*a)->ident, (*b)->ident);
    return diff < 0 ? -1 : (diff > 0 ? 1 : 0);
}

static int find_emp(Registry *reg, const char *ident) {
    for (int index = 0; index < MAX_EMP; ++index) {
        if (reg->emps[index].used && strcmp(reg->emps[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

static int find_task(Registry *reg, const char *ident) {
    for (int index = 0; index < MAX_TASK; ++index) {
        if (reg->tasks[index].used && strcmp(reg->tasks[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

void reg_init(Registry *reg) {
    (void)memset(reg, 0, sizeof *reg);
}

StatusCode reg_add_emp(Registry *reg, const Employee *employee) {
    if (find_emp(reg, employee->ident) >= 0) {
        return ST_DUPLICATE;
    }
    for (int index = 0; index < MAX_EMP; ++index) {
        if (!reg->emps[index].used) {
            reg->emps[index] = *employee;
            reg->emps[index].used = true;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode reg_add_task(Registry *reg, const Task *task) {
    if (find_task(reg, task->ident) >= 0) {
        return ST_DUPLICATE;
    }
    for (int index = 0; index < MAX_TASK; ++index) {
        if (!reg->tasks[index].used) {
            reg->tasks[index] = *task;
            reg->tasks[index].used = true;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

Employee *reg_get_emp(Registry *reg, const char *ident) {
    int index = find_emp(reg, ident);
    return index < 0 ? NULL : &reg->emps[index];
}

Task *reg_get_task(Registry *reg, const char *ident) {
    int index = find_task(reg, ident);
    return index < 0 ? NULL : &reg->tasks[index];
}

StatusCode reg_require_emp(Registry *reg, const char *ident, Employee **out) {
    Employee *found = reg_get_emp(reg, ident);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    *out = found;
    return ST_OK;
}

StatusCode reg_require_task(Registry *reg, const char *ident, Task **out) {
    Task *found = reg_get_task(reg, ident);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    *out = found;
    return ST_OK;
}

void reg_drop_emp(Registry *reg, const char *ident) {
    int index = find_emp(reg, ident);
    if (index >= 0) {
        reg->emps[index].used = false;
    }
}

void reg_drop_task(Registry *reg, const char *ident) {
    int index = find_task(reg, ident);
    if (index >= 0) {
        reg->tasks[index].used = false;
    }
}

void reg_restore_emp(Registry *reg, const Employee *employee) {
    for (int index = 0; index < MAX_EMP; ++index) {
        if (!reg->emps[index].used) {
            reg->emps[index] = *employee;
            reg->emps[index].used = true;
            return;
        }
    }
}

void reg_restore_task(Registry *reg, const Task *task) {
    for (int index = 0; index < MAX_TASK; ++index) {
        if (!reg->tasks[index].used) {
            reg->tasks[index] = *task;
            reg->tasks[index].used = true;
            return;
        }
    }
}

int reg_emp_rows(Registry *reg, Employee **rows) {
    int count = 0;
    for (int index = 0; index < MAX_EMP; ++index) {
        if (reg->emps[index].used) {
            rows[count] = &reg->emps[index];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Employee *), cmp_emp_ident);
    return count;
}

int reg_task_rows(Registry *reg, Task **rows) {
    int count = 0;
    for (int index = 0; index < MAX_TASK; ++index) {
        if (reg->tasks[index].used) {
            rows[count] = &reg->tasks[index];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Task *), cmp_task_ident);
    return count;
}

Counts reg_counts(Registry *reg) {
    Counts counts;
    (void)memset(&counts, 0, sizeof counts);
    for (int index = 0; index < MAX_EMP; ++index) {
        if (reg->emps[index].used) {
            counts.employees += 1;
        }
    }
    for (int index = 0; index < MAX_TASK; ++index) {
        if (!reg->tasks[index].used) {
            continue;
        }
        counts.tasks += 1;
        if (dom_open(&reg->tasks[index])) {
            counts.open += 1;
        } else if (dom_active(&reg->tasks[index])) {
            counts.active += 1;
        } else {
            counts.complete += 1;
        }
    }
    return counts;
}

int64_t reg_assigned_effort(Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < MAX_TASK; ++index) {
        if (reg->tasks[index].used && dom_active(&reg->tasks[index])) {
            total += reg->tasks[index].effort;
        }
    }
    return total;
}

int64_t reg_total_capacity(Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < MAX_EMP; ++index) {
        if (reg->emps[index].used) {
            total += reg->emps[index].capacity;
        }
    }
    return total;
}
