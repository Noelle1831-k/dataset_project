#include "common.h"

typedef struct {
    char dept[9];
    int64_t people;
    int64_t used;
    int64_t capacity;
} DeptRoll;

int64_t met_basis(int64_t used, int64_t capacity) {
    if (capacity <= 0) return 0;
    return used * 10000 / capacity;
}

static StatusCode summary_report(const Registry *registry) {
    int64_t counts[4];
    reg_counts(registry, counts);
    int64_t approved_days = 0;
    for (size_t i = 0; i < registry->request_count; ++i) {
        if (strcmp(registry->requests[i].status, "APPROVED") == 0) {
            approved_days += registry->requests[i].days;
        }
    }
    int64_t used_total = 0;
    int64_t capacity = 0;
    DeptRoll departments[MAX_EMPLOYEES];
    size_t dept_count = 0;
    for (size_t i = 0; i < registry->employee_count; ++i) {
        const Employee *employee = &registry->employees[i];
        used_total += employee->used;
        capacity += dom_capacity(employee);
        size_t found = dept_count;
        for (size_t j = 0; j < dept_count; ++j) {
            if (strcmp(departments[j].dept, employee->dept) == 0) {
                found = j;
                break;
            }
        }
        if (found == dept_count) {
            strcpy(departments[dept_count].dept, employee->dept);
            departments[dept_count].people = 0;
            departments[dept_count].used = 0;
            departments[dept_count].capacity = 0;
            dept_count++;
        }
        departments[found].people++;
        departments[found].used += employee->used;
        departments[found].capacity += dom_capacity(employee);
    }
    for (size_t i = 1; i < dept_count; ++i) {
        DeptRoll key = departments[i];
        size_t j = i;
        while (j > 0 && strcmp(departments[j - 1].dept, key.dept) > 0) {
            departments[j] = departments[j - 1];
            j--;
        }
        departments[j] = key;
    }
    printf("OK REPORT employees=%zu requests=%zu pending=%" PRId64
           " approved=%" PRId64 " rejected=%" PRId64 " cancelled=%" PRId64
           " approved_days=%" PRId64 " used_total=%" PRId64
           " utilization_bp=%" PRId64 "\n", registry->employee_count,
           registry->request_count, counts[0], counts[1], counts[2], counts[3],
           approved_days, used_total, met_basis(used_total, capacity));
    for (size_t i = 0; i < dept_count; ++i) {
        printf("DEPT dept=%s employees=%" PRId64 " used=%" PRId64
               " capacity=%" PRId64 " utilization_bp=%" PRId64 "\n",
               departments[i].dept, departments[i].people, departments[i].used,
               departments[i].capacity, met_basis(departments[i].used,
                                                   departments[i].capacity));
    }
    return ST_OK;
}

static StatusCode leaderboard_report(const Registry *registry, int64_t top) {
    const Employee *ranked[MAX_EMPLOYEES];
    size_t count = 0;
    for (size_t i = 0; i < registry->employee_count; ++i) {
        const Employee *employee = &registry->employees[i];
        size_t j = count;
        while (j > 0 &&
               (ranked[j - 1]->used < employee->used ||
                (ranked[j - 1]->used == employee->used &&
                 strcmp(ranked[j - 1]->emp, employee->emp) > 0))) {
            ranked[j] = ranked[j - 1];
            j--;
        }
        ranked[j] = employee;
        count++;
    }
    size_t shown = count;
    if ((size_t)top < shown) shown = (size_t)top;
    printf("OK REPORT mode=leaderboard count=%zu top=%" PRId64 "\n", shown, top);
    for (size_t i = 0; i < shown; ++i) {
        const Employee *employee = ranked[i];
        printf("RANK rank=%zu emp=%s dept=%s used=%" PRId64 " balance=%" PRId64
               " capacity=%" PRId64 " utilization_bp=%" PRId64 "\n",
               i + 1, employee->emp, employee->dept, employee->used,
               employee->balance, dom_capacity(employee),
               met_basis(employee->used, dom_capacity(employee)));
    }
    return ST_OK;
}

StatusCode met_report(const Registry *registry, const Args *args) {
    static const char *optional[] = {"mode", "top"};
    StatusCode status = lex_require(args, NULL, 0, optional, 2);
    if (status != ST_OK) return status;
    const char *mode_value = arg_get(args, "mode");
    if (mode_value == NULL) mode_value = "summary";
    size_t mode_length = strlen(mode_value);
    if (mode_length == 0 || mode_length > 12) return ST_BAD_ARG;
    char mode[16];
    for (size_t i = 0; i < mode_length; ++i) {
        mode[i] = (char)tolower((unsigned char)mode_value[i]);
    }
    mode[mode_length] = '\0';
    if (strcmp(mode, "summary") == 0) {
        if (arg_get(args, "top") != NULL) return ST_BAD_ARG;
        return summary_report(registry);
    }
    if (strcmp(mode, "leaderboard") == 0) {
        const char *top_value = arg_get(args, "top");
        if (top_value == NULL) top_value = "3";
        int64_t top = 0;
        status = lex_i64(top_value, 1, 20, &top);
        if (status != ST_OK) return status;
        return leaderboard_report(registry, top);
    }
    return ST_BAD_ARG;
}
