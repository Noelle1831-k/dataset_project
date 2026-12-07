#include "common.h"

static const char *const REGISTER_KEYS[] = {"emp", "name", "skill", "capacity"};
static const char *const ADD_KEYS[] = {"task", "title", "skill", "effort", "priority"};
static const char *const ASSIGN_KEYS[] = {"task", "emp"};
static const char *const PROGRESS_KEYS[] = {"task", "delta"};
static const char *const REMOVE_KEYS[] = {"emp", "task"};

static int cmp_backlog(const void *left, const void *right) {
    Task *const *a = (Task *const *)left;
    Task *const *b = (Task *const *)right;
    if ((*a)->priority != (*b)->priority) {
        return (*a)->priority > (*b)->priority ? -1 : 1;
    }
    if ((*a)->skill != (*b)->skill) {
        return (*a)->skill > (*b)->skill ? -1 : 1;
    }
    return strcmp((*a)->ident, (*b)->ident);
}

static bool better_candidate(const Employee *candidate, const Task *task,
                             const Employee *best) {
    if (best == NULL) {
        return true;
    }
    int64_t margin = candidate->skill - task->skill;
    int64_t best_margin = best->skill - task->skill;
    if (margin != best_margin) {
        return margin < best_margin;
    }
    if (candidate->load != best->load) {
        return candidate->load < best->load;
    }
    return strcmp(candidate->ident, best->ident) < 0;
}

StatusCode ops_register(Registry *reg, Journal *journal, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, REGISTER_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    const char *ident = NULL;
    const char *name = NULL;
    int64_t skill = 0;
    int64_t capacity = 0;
    status = lex_str(fields, "emp", 16, &ident);
    if (status != ST_OK) {
        return status;
    }
    status = lex_str(fields, "name", 24, &name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "skill", SKILL_MIN, SKILL_MAX, &skill);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "capacity", CAPACITY_MIN, CAPACITY_MAX, &capacity);
    if (status != ST_OK) {
        return status;
    }
    Employee employee = dom_make_employee(ident, name, skill, capacity);
    status = reg_add_emp(reg, &employee);
    if (status != ST_OK) {
        return status;
    }
    Record record;
    jrn_record(journal, &record, JR_ADD_EMP);
    (void)strcpy(record.ident, ident);
    jrn_push(journal, &record);
    printf("OK REGISTER emp=%s skill=%" PRId64 " capacity=%" PRId64 "\n",
           ident, skill, capacity);
    return ST_OK;
}

StatusCode ops_add_task(Registry *reg, Journal *journal, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, ADD_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    const char *ident = NULL;
    const char *title = NULL;
    int64_t skill = 0;
    int64_t effort = 0;
    int64_t priority = 0;
    status = lex_str(fields, "task", 16, &ident);
    if (status != ST_OK) {
        return status;
    }
    status = lex_str(fields, "title", 24, &title);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "skill", SKILL_MIN, SKILL_MAX, &skill);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "effort", EFFORT_MIN, EFFORT_MAX, &effort);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "priority", PRIORITY_MIN, PRIORITY_MAX, &priority);
    if (status != ST_OK) {
        return status;
    }
    Task task = dom_make_task(ident, title, skill, effort, priority);
    status = reg_add_task(reg, &task);
    if (status != ST_OK) {
        return status;
    }
    Record record;
    jrn_record(journal, &record, JR_ADD_TASK);
    (void)strcpy(record.ident, ident);
    jrn_push(journal, &record);
    printf("OK ADD task=%s skill=%" PRId64 " effort=%" PRId64
           " priority=%" PRId64 "\n", ident, skill, effort, priority);
    return ST_OK;
}

StatusCode ops_assign(Registry *reg, Journal *journal, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, ASSIGN_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    const char *task_id = NULL;
    const char *emp_id = NULL;
    status = lex_str(fields, "task", 16, &task_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_str(fields, "emp", 16, &emp_id);
    if (status != ST_OK) {
        return status;
    }
    Task *task = NULL;
    Employee *employee = NULL;
    status = reg_require_task(reg, task_id, &task);
    if (status != ST_OK) {
        return status;
    }
    status = reg_require_emp(reg, emp_id, &employee);
    if (status != ST_OK) {
        return status;
    }
    if (!dom_open(task)) {
        return ST_STATE;
    }
    status = dom_eligibility(employee, task);
    if (status != ST_OK) {
        return status;
    }
    dom_bind(employee, task);
    Record record;
    jrn_record(journal, &record, JR_BIND);
    (void)strcpy(record.task, task_id);
    (void)strcpy(record.emp, emp_id);
    jrn_push(journal, &record);
    printf("OK ASSIGN task=%s emp=%s load=%" PRId64 "/%" PRId64 "\n",
           task_id, emp_id, employee->load, employee->capacity);
    return ST_OK;
}

StatusCode ops_auto(Registry *reg, Journal *journal, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    Task *backlog[MAX_TASK];
    int backlog_count = 0;
    for (int index = 0; index < MAX_TASK; ++index) {
        if (reg->tasks[index].used && dom_open(&reg->tasks[index])) {
            backlog[backlog_count++] = &reg->tasks[index];
        }
    }
    qsort(backlog, (size_t)backlog_count, sizeof(Task *), cmp_backlog);
    Employee *employees[MAX_EMP];
    int employee_count = reg_emp_rows(reg, employees);
    int64_t assigned = 0;
    int64_t skipped = 0;
    for (int slot = 0; slot < backlog_count; ++slot) {
        Task *task = backlog[slot];
        Employee *best = NULL;
        for (int row = 0; row < employee_count; ++row) {
            Employee *candidate = employees[row];
            if (dom_eligibility(candidate, task) != ST_OK) {
                continue;
            }
            if (better_candidate(candidate, task, best)) {
                best = candidate;
            }
        }
        if (best == NULL) {
            skipped += 1;
            continue;
        }
        dom_bind(best, task);
        Record record;
        jrn_record(journal, &record, JR_BIND);
        (void)strcpy(record.task, task->ident);
        (void)strcpy(record.emp, best->ident);
        jrn_push(journal, &record);
        assigned += 1;
        printf("ASSIGN task=%s emp=%s load=%" PRId64 "/%" PRId64 "\n",
               task->ident, best->ident, best->load, best->capacity);
    }
    printf("AUTO assigned=%" PRId64 " skipped=%" PRId64 "\n", assigned, skipped);
    return ST_OK;
}

StatusCode ops_progress(Registry *reg, Journal *journal, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, PROGRESS_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    const char *task_id = NULL;
    int64_t delta = 0;
    status = lex_str(fields, "task", 16, &task_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(fields, "delta", 1, 100, &delta);
    if (status != ST_OK) {
        return status;
    }
    Task *task = NULL;
    status = reg_require_task(reg, task_id, &task);
    if (status != ST_OK) {
        return status;
    }
    if (!dom_active(task)) {
        return ST_STATE;
    }
    int64_t previous = task->progress;
    TaskState previous_state = task->state;
    TaskState next_state = dom_advance(task, delta);
    Record record;
    jrn_record(journal, &record, JR_PROGRESS);
    (void)strcpy(record.task, task_id);
    (void)strcpy(record.emp, task->owner);
    record.progress = previous;
    record.state = previous_state;
    if (next_state == TASK_COMPLETE) {
        Employee *owner = reg_get_emp(reg, task->owner);
        if (owner != NULL) {
            owner->load -= task->effort;
            if (owner->load < 0) {
                owner->load = 0;
            }
        }
        record.freed = task->effort;
    }
    jrn_push(journal, &record);
    printf("OK PROGRESS task=%s progress=%" PRId64 " status=%s\n",
           task_id, task->progress, dom_state_name(task->state));
    return ST_OK;
}

static StatusCode remove_employee(Registry *reg, Journal *journal, const char *ident) {
    Employee *employee = NULL;
    StatusCode status = reg_require_emp(reg, ident, &employee);
    if (status != ST_OK) {
        return status;
    }
    if (employee->tasks > 0) {
        return ST_BUSY;
    }
    Record record;
    jrn_record(journal, &record, JR_DEL_EMP);
    (void)strcpy(record.ident, employee->ident);
    (void)strcpy(record.name, employee->name);
    record.skill = employee->skill;
    record.capacity = employee->capacity;
    record.load = employee->load;
    record.tasks = employee->tasks;
    jrn_push(journal, &record);
    reg_drop_emp(reg, ident);
    printf("OK REMOVE emp=%s\n", ident);
    return ST_OK;
}

static StatusCode remove_task(Registry *reg, Journal *journal, const char *ident) {
    Task *task = NULL;
    StatusCode status = reg_require_task(reg, ident, &task);
    if (status != ST_OK) {
        return status;
    }
    if (dom_active(task)) {
        return ST_BUSY;
    }
    Record record;
    jrn_record(journal, &record, JR_DEL_TASK);
    (void)strcpy(record.ident, task->ident);
    (void)strcpy(record.title, task->title);
    (void)strcpy(record.owner, task->owner);
    record.skill = task->skill;
    record.effort = task->effort;
    record.priority = task->priority;
    record.progress = task->progress;
    record.state = task->state;
    jrn_push(journal, &record);
    char owner[ID_LEN];
    (void)strcpy(owner, task->owner);
    reg_drop_task(reg, ident);
    if (owner[0] != '\0') {
        Employee *holder = reg_get_emp(reg, owner);
        if (holder != NULL && holder->tasks > 0) {
            holder->tasks -= 1;
        }
    }
    printf("OK REMOVE task=%s\n", ident);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, REMOVE_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    bool has_emp = lex_has(fields, "emp");
    bool has_task = lex_has(fields, "task");
    if (!has_emp && !has_task) {
        return ST_MISSING;
    }
    if (has_emp && has_task) {
        return ST_SYNTAX;
    }
    const char *ident = NULL;
    if (has_emp) {
        status = lex_str(fields, "emp", 16, &ident);
        if (status != ST_OK) {
            return status;
        }
        return remove_employee(reg, journal, ident);
    }
    status = lex_str(fields, "task", 16, &ident);
    if (status != ST_OK) {
        return status;
    }
    return remove_task(reg, journal, ident);
}
