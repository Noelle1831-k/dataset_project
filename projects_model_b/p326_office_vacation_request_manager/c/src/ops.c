#include "common.h"

StatusCode ops_register(Engine *engine, const Args *args) {
    static const char *required[] = {"emp", "name", "dept", "balance"};
    StatusCode status = lex_require(args, required, 4, NULL, 0);
    if (status != ST_OK) return status;
    int64_t balance = 0;
    status = lex_i64(arg_get(args, "balance"), 0, 365, &balance);
    if (status != ST_OK) return status;
    Employee employee;
    status = dom_build_employee(arg_get(args, "emp"), arg_get(args, "name"),
                                arg_get(args, "dept"), balance, &employee);
    if (status != ST_OK) return status;
    if (reg_find_employee(&engine->registry, employee.emp) != NULL) return ST_DUP;
    if (engine->registry.employee_count >= MAX_EMPLOYEES) return ST_LIMIT;
    jrn_record(&engine->journal, &engine->registry);
    status = reg_add_employee(&engine->registry, &employee);
    if (status != ST_OK) return status;
    printf("OK REGISTER emp=%s name=%s dept=%s balance=%" PRId64 "\n",
           employee.emp, employee.name, employee.dept, employee.balance);
    return ST_OK;
}

StatusCode ops_request(Engine *engine, const Args *args) {
    static const char *required[] = {"req", "emp", "start", "days"};
    static const char *optional[] = {"reason"};
    StatusCode status = lex_require(args, required, 4, optional, 1);
    if (status != ST_OK) return status;
    int64_t days = 0;
    status = lex_i64(arg_get(args, "days"), 1, 60, &days);
    if (status != ST_OK) return status;
    const char *reason = arg_get(args, "reason");
    if (reason == NULL) reason = "PTO";
    Request item;
    status = dom_build_request(arg_get(args, "req"), arg_get(args, "emp"),
                               arg_get(args, "start"), days, reason, &item);
    if (status != ST_OK) return status;
    if (reg_find_employee(&engine->registry, item.emp) == NULL) return ST_NOT_FOUND;
    if (reg_find_request(&engine->registry, item.req) != NULL) return ST_DUP;
    if (engine->registry.request_count >= MAX_REQUESTS) return ST_LIMIT;
    for (size_t i = 0; i < engine->registry.request_count; ++i) {
        const Request *existing = &engine->registry.requests[i];
        if (strcmp(existing->emp, item.emp) != 0) continue;
        if (strcmp(existing->status, "PENDING") != 0 &&
            strcmp(existing->status, "APPROVED") != 0) continue;
        if (item.start_ord <= dom_request_end(existing) &&
            existing->start_ord <= dom_request_end(&item)) return ST_OVERLAP;
    }
    jrn_record(&engine->journal, &engine->registry);
    status = reg_add_request(&engine->registry, &item);
    if (status != ST_OK) return status;
    printf("OK REQUEST req=%s emp=%s start=%" PRId64 " days=%" PRId64
           " reason=%s status=PENDING\n", item.req, item.emp, item.start,
           item.days, item.reason);
    return ST_OK;
}

StatusCode ops_decide(Engine *engine, const Args *args) {
    static const char *required[] = {"req", "decision", "manager"};
    static const char *optional[] = {"note"};
    StatusCode status = lex_require(args, required, 3, optional, 1);
    if (status != ST_OK) return status;
    char manager[17];
    char note[21];
    status = lex_text(arg_get(args, "manager"), 16, manager);
    if (status != ST_OK) return status;
    const char *note_value = arg_get(args, "note");
    if (note_value == NULL) note_value = "-";
    status = lex_text(note_value, 20, note);
    if (status != ST_OK) return status;
    const char *new_status = NULL;
    status = dom_decision(arg_get(args, "decision"), &new_status);
    if (status != ST_OK) return status;
    Request *item = reg_find_request(&engine->registry, arg_get(args, "req"));
    if (item == NULL) return ST_NOT_FOUND;
    if (strcmp(item->status, "PENDING") != 0) return ST_STATE;
    Employee *employee = reg_find_employee(&engine->registry, item->emp);
    if (employee == NULL) return ST_NOT_FOUND;
    if (strcmp(new_status, "APPROVED") == 0 && employee->balance < item->days) {
        return ST_BALANCE;
    }
    jrn_record(&engine->journal, &engine->registry);
    strcpy(item->status, new_status);
    strcpy(item->manager, manager);
    strcpy(item->note, note);
    if (strcmp(new_status, "APPROVED") == 0) {
        employee->balance -= item->days;
        employee->used += item->days;
    }
    printf("OK DECIDE req=%s status=%s manager=%s note=%s balance=%" PRId64
           " used=%" PRId64 "\n", item->req, item->status, manager, note,
           employee->balance, employee->used);
    return ST_OK;
}

StatusCode ops_cancel(Engine *engine, const Args *args) {
    static const char *required[] = {"req", "actor"};
    StatusCode status = lex_require(args, required, 2, NULL, 0);
    if (status != ST_OK) return status;
    char actor[17];
    status = lex_text(arg_get(args, "actor"), 16, actor);
    if (status != ST_OK) return status;
    Request *item = reg_find_request(&engine->registry, arg_get(args, "req"));
    if (item == NULL) return ST_NOT_FOUND;
    if (strcmp(item->status, "PENDING") != 0 &&
        strcmp(item->status, "APPROVED") != 0) return ST_STATE;
    if (strcmp(actor, item->emp) != 0) return ST_STATE;
    Employee *employee = reg_find_employee(&engine->registry, item->emp);
    if (employee == NULL) return ST_NOT_FOUND;
    const int64_t refunded = strcmp(item->status, "APPROVED") == 0 ? item->days : 0;
    jrn_record(&engine->journal, &engine->registry);
    strcpy(item->status, "CANCELLED");
    if (refunded > 0) {
        employee->balance += refunded;
        employee->used -= refunded;
    }
    printf("OK CANCEL req=%s status=CANCELLED refunded=%" PRId64
           " balance=%" PRId64 " used=%" PRId64 "\n", item->req, refunded,
           employee->balance, employee->used);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Args *args) {
    static const char *optional[] = {"steps"};
    StatusCode status = lex_require(args, NULL, 0, optional, 1);
    if (status != ST_OK) return status;
    const char *value = arg_get(args, "steps");
    if (value == NULL) value = "1";
    int64_t steps = 0;
    status = lex_i64(value, 1, 1000, &steps);
    if (status != ST_OK) return status;
    status = jrn_rollback(&engine->journal, steps, &engine->registry);
    if (status != ST_OK) return status;
    printf("OK ROLLBACK steps=%" PRId64 " journal=%zu\n", steps,
           engine->journal.count);
    return ST_OK;
}
