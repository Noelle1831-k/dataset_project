#include "common.h"

static StatusCode require_keys(const Args *args, const char *const *keys, int count) {
    int index;
    for (index = 0; index < count; ++index) {
        if (!lex_has(args, keys[index])) return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode ops_register(Registry *registry, Journal *journal, const Args *args, OutBuf *out) {
    static const char *const allowed[] = {"emp", "name", "capacity", "skill"};
    static const char *const required[] = {"emp", "name", "capacity", "skill"};
    char emp_id[32];
    char name[48];
    int64_t capacity;
    int64_t skill;
    StatusCode status;
    Employee employee;
    status = lex_reject_extra(args, allowed, 4);
    if (status == ST_OK) status = require_keys(args, required, 4);
    if (status != ST_OK) return status;
    if (lex_id(lex_get(args, "emp"), emp_id) != ST_OK) return ST_ARG;
    if (lex_name(lex_get(args, "name"), name) != ST_OK) return ST_ARG;
    status = lex_int(lex_get(args, "capacity"), 1, 1000, &capacity);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(args, "skill"), 1, 100, &skill);
    if (status != ST_OK) return status;
    if (reg_employee(registry, emp_id) != NULL) return ST_DUPLICATE;
    if (!jrn_record(journal, registry)) return ST_RANGE;
    dom_make_employee(&employee, emp_id, name, capacity, skill);
    reg_add_employee(registry, &employee);
    out_add(out, "OK REGISTER emp=%s name=%s capacity=%" PRId64 " skill=%" PRId64,
            emp_id, name, capacity, skill);
    return ST_OK;
}

StatusCode ops_assign(Registry *registry, Journal *journal, const Args *args, OutBuf *out) {
    static const char *const allowed[] = {"task", "emp", "effort", "priority"};
    static const char *const required[] = {"task", "emp", "effort", "priority"};
    char task_id[32];
    char emp_id[32];
    int64_t effort;
    int64_t priority;
    int64_t load;
    StatusCode status;
    Employee *employee;
    Task task;
    status = lex_reject_extra(args, allowed, 4);
    if (status == ST_OK) status = require_keys(args, required, 4);
    if (status != ST_OK) return status;
    if (lex_id(lex_get(args, "task"), task_id) != ST_OK) return ST_ARG;
    if (lex_id(lex_get(args, "emp"), emp_id) != ST_OK) return ST_ARG;
    status = lex_int(lex_get(args, "effort"), 1, 1000, &effort);
    if (status != ST_OK) return status;
    status = lex_int(lex_get(args, "priority"), 1, 5, &priority);
    if (status != ST_OK) return status;
    employee = reg_employee(registry, emp_id);
    if (employee == NULL) return ST_NOT_FOUND;
    if (reg_task(registry, task_id) != NULL) return ST_DUPLICATE;
    load = reg_load(registry, emp_id);
    if (!dom_has_room(employee, load, effort)) return ST_OVERLOAD;
    if (!jrn_record(journal, registry)) return ST_RANGE;
    dom_make_task(&task, task_id, emp_id, effort, priority);
    reg_add_task(registry, &task);
    out_add(out, "OK ASSIGN task=%s emp=%s load=%" PRId64 " util=%" PRId64,
            task_id, emp_id, load + effort, dom_utilization(load + effort, employee->capacity));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const Args *args, OutBuf *out) {
    StatusCode status;
    if (lex_has(args, "emp")) {
        static const char *const allowed_emp[] = {"emp", "capacity"};
        char emp_id[32];
        int64_t capacity;
        int64_t load;
        Employee *employee;
        status = lex_reject_extra(args, allowed_emp, 2);
        if (status == ST_OK && !lex_has(args, "capacity")) status = ST_SYNTAX;
        if (status != ST_OK) return status;
        if (lex_id(lex_get(args, "emp"), emp_id) != ST_OK) return ST_ARG;
        status = lex_int(lex_get(args, "capacity"), 1, 1000, &capacity);
        if (status != ST_OK) return status;
        employee = reg_employee(registry, emp_id);
        if (employee == NULL) return ST_NOT_FOUND;
        load = reg_load(registry, emp_id);
        if (load > capacity) return ST_OVERLOAD;
        if (!jrn_record(journal, registry)) return ST_RANGE;
        employee->capacity = capacity;
        out_add(out, "OK UPDATE emp=%s capacity=%" PRId64 " load=%" PRId64, emp_id, capacity, load);
        return ST_OK;
    }
    {
        static const char *const allowed_task[] = {"task", "status"};
        char task_id[32];
        int next_status;
        int64_t load;
        Task *task;
        Employee *employee;
        status = lex_reject_extra(args, allowed_task, 2);
        if (status == ST_OK && !lex_has(args, "task")) status = ST_SYNTAX;
        if (status == ST_OK && !lex_has(args, "status")) status = ST_SYNTAX;
        if (status != ST_OK) return status;
        if (lex_id(lex_get(args, "task"), task_id) != ST_OK) return ST_ARG;
        if (lex_status(lex_get(args, "status"), &next_status) != ST_OK) return ST_ARG;
        task = reg_task(registry, task_id);
        if (task == NULL) return ST_NOT_FOUND;
        if (task->done == next_status) {
            out_add(out, "OK UPDATE task=%s status=%s unchanged=1",
                    task_id, next_status == 0 ? "OPEN" : "DONE");
            return ST_OK;
        }
        load = reg_load(registry, task->emp_id);
        employee = reg_employee(registry, task->emp_id);
        if (next_status == 0 && (employee == NULL || load + task->effort > employee->capacity)) {
            return ST_OVERLOAD;
        }
        if (!jrn_record(journal, registry)) return ST_RANGE;
        task->done = next_status;
        out_add(out, "OK UPDATE task=%s status=%s load=%" PRId64, task_id,
                next_status == 0 ? "OPEN" : "DONE",
                next_status == 1 ? load - task->effort : load + task->effort);
        return ST_OK;
    }
}

StatusCode ops_remove(Registry *registry, Journal *journal, const Args *args, OutBuf *out) {
    StatusCode status;
    if (lex_has(args, "emp")) {
        static const char *const allowed_emp[] = {"emp"};
        char emp_id[32];
        int removed;
        status = lex_reject_extra(args, allowed_emp, 1);
        if (status != ST_OK) return status;
        if (lex_id(lex_get(args, "emp"), emp_id) != ST_OK) return ST_ARG;
        if (reg_employee(registry, emp_id) == NULL) return ST_NOT_FOUND;
        if (!jrn_record(journal, registry)) return ST_RANGE;
        removed = reg_remove_employee(registry, emp_id);
        out_add(out, "OK REMOVE emp=%s tasks=%d", emp_id, removed);
        return ST_OK;
    }
    {
        static const char *const allowed_task[] = {"task"};
        char task_id[32];
        char emp_id[32];
        Task *task;
        status = lex_reject_extra(args, allowed_task, 1);
        if (status == ST_OK && !lex_has(args, "task")) status = ST_SYNTAX;
        if (status != ST_OK) return status;
        if (lex_id(lex_get(args, "task"), task_id) != ST_OK) return ST_ARG;
        task = reg_task(registry, task_id);
        if (task == NULL) return ST_NOT_FOUND;
        snprintf(emp_id, sizeof(emp_id), "%s", task->emp_id);
        if (!jrn_record(journal, registry)) return ST_RANGE;
        reg_remove_task(registry, task_id);
        out_add(out, "OK REMOVE task=%s emp=%s", task_id, emp_id);
        return ST_OK;
    }
}
