#include "common.h"

int64_t dom_performance(const Employee *employee) {
    int64_t value = employee->skill - employee->load / 2 + employee->satisfaction / 10;
    if (value < 0) return 0;
    if (value > 100) return 100;
    return value;
}

const char *dom_status(const Employee *employee) {
    if (dom_performance(employee) >= 80 && employee->satisfaction >= 60) return "STAR";
    if (employee->load > 80 || employee->satisfaction < 45) return "AT_RISK";
    return "ACTIVE";
}

bool dom_build(const char *eid, const char *role, int64_t skill, int64_t salary, Employee *out) {
    if (!lex_role(role) || skill < 0 || skill > 100 || salary < 10 || salary > 1000) return false;
    memset(out, 0, sizeof(*out));
    snprintf(out->eid, sizeof(out->eid), "%s", eid);
    snprintf(out->role, sizeof(out->role), "%s", role);
    snprintf(out->task, sizeof(out->task), "%s", "-");
    out->skill = skill;
    out->salary = salary;
    out->satisfaction = 50 + skill / 2;
    return true;
}

void dom_format(const Employee *employee, char *out, size_t size) {
    snprintf(out, size,
        "EMP id=%s role=%s skill=%" PRId64 " salary=%" PRId64 " load=%" PRId64
        " perf=%" PRId64 " sat=%" PRId64 " status=%s",
        employee->eid, employee->role, employee->skill, employee->salary, employee->load,
        dom_performance(employee), employee->satisfaction, dom_status(employee));
}
