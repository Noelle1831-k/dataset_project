#include "common.h"

static int cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_median(int64_t *values, int count) {
    if (count == 0) return 0;
    qsort(values, (size_t)count, sizeof(int64_t), cmp_i64);
    int middle = count / 2;
    if (count % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    if (count == 0) return 0;
    int index = (count * percent) / 100;
    if (index >= count) index = count - 1;
    return values[index];
}

StatusCode met_summary(const State *state) {
    int count = state->registry.count;
    int64_t payroll = reg_payroll(&state->registry);
    int64_t sat_total = 0;
    int64_t skill_total = 0;
    int64_t *skills = NULL;
    if (count > 0) {
        skills = (int64_t *)malloc((size_t)count * sizeof(int64_t));
        if (skills == NULL) return ST_BAD_ARG;
    }
    int at = 0;
    for (const EmpNode *node = state->registry.head; node != NULL; node = node->next) {
        skills[at++] = node->emp.skill;
        skill_total += node->emp.skill;
        sat_total += node->emp.satisfaction;
    }
    int risky = reg_risky(&state->registry);
    int star = reg_star(&state->registry);
    int64_t avg_skill = 0;
    int64_t avg_sat = 0;
    int64_t med = 0;
    int64_t p90 = 0;
    if (count > 0) {
        avg_skill = skill_total / count;
        avg_sat = sat_total / count;
        med = met_median(skills, count);
        p90 = met_percentile(skills, count, 90);
    }
    free(skills);
    printf("REPORT summary count=%d budget=%" PRId64 " capacity=%" PRId64
        " payroll=%" PRId64 " avg_skill=%" PRId64 " avg_sat=%" PRId64
        " median_skill=%" PRId64 " p90_skill=%" PRId64 " risky=%d star=%d\n",
        count, state->budget, state->capacity, payroll, avg_skill, avg_sat, med, p90, risky, star);
    return ST_OK;
}

StatusCode met_employee(const Employee *employee) {
    char line[320];
    dom_format(employee, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

StatusCode met_filter(Employee **rows, int count) {
    printf("REPORT filter count=%d\n", count);
    for (int i = 0; i < count; i++) {
        char line[320];
        dom_format(rows[i], line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

StatusCode met_leader(Employee **rows, int count, const LeaderSpec *spec) {
    printf("REPORT leader metric=%s top=%" PRId64 "\n", spec->metric, spec->top);
    for (int i = 0; i < count; i++) {
        int64_t value = strcmp(spec->metric, "skill") == 0 ? rows[i]->skill :
            strcmp(spec->metric, "perf") == 0 ? dom_performance(rows[i]) : rows[i]->satisfaction;
        printf("RANK n=%d id=%s value=%" PRId64 "\n", i + 1, rows[i]->eid, value);
    }
    return ST_OK;
}

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_STATE: return "STATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUP: return "DUP";
        case ST_CAPACITY: return "CAPACITY";
        case ST_BUDGET: return "BUDGET";
        case ST_JOURNAL: return "JOURNAL";
        default: return "SYNTAX";
    }
}
