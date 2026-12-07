#include "app.h"

void format_employee(const Employee *emp, char *buffer, size_t size) {
    const char *status = emp->task;
    if (status[0] == '\0') {
        status = "-";
    }
    snprintf(buffer, size, "E %d %s %d %d %d %d %d %s %d %d",
             emp->id, emp->role, emp->skill, emp->perf, emp->wage,
             emp->trainings, emp->completed, status, emp->priority, emp->effort);
}

int list_records(State *st, Employee **out) {
    return collect_sorted(st, out);
}

int query_role(State *st, const char *role, Employee **out) {
    Employee *sorted[MAX_EMPLOYEES];
    int total = collect_sorted(st, sorted);
    int count = 0;
    int i = 0;
    for (i = 0; i < total; i++) {
        if (strcmp(sorted[i]->role, role) == 0) {
            out[count] = sorted[i];
            count++;
        }
    }
    return count;
}
