#include "common.h"

static char leader_metric[8] = "skill";

bool srch_matches(const Employee *employee, const FilterSpec *spec) {
    if (spec->has_role && strcmp(employee->role, spec->role) != 0) return false;
    if (employee->skill < (spec->has_min_skill ? spec->min_skill : 0)) return false;
    if (employee->salary > (spec->has_max_salary ? spec->max_salary : 1000)) return false;
    if (employee->load > (spec->has_max_load ? spec->max_load : 100)) return false;
    if (dom_performance(employee) < (spec->has_min_perf ? spec->min_perf : 0)) return false;
    return true;
}

static int cmp_filter(const void *left, const void *right) {
    const Employee *a = *(const Employee *const *)left;
    const Employee *b = *(const Employee *const *)right;
    if (a->skill != b->skill) return a->skill > b->skill ? -1 : 1;
    if (a->salary != b->salary) return a->salary < b->salary ? -1 : 1;
    return strcmp(a->eid, b->eid);
}

static int64_t srch_value(const Employee *employee, const char *metric) {
    if (strcmp(metric, "skill") == 0) return employee->skill;
    if (strcmp(metric, "perf") == 0) return dom_performance(employee);
    return employee->satisfaction;
}

static int cmp_leader(const void *left, const void *right) {
    const Employee *a = *(const Employee *const *)left;
    const Employee *b = *(const Employee *const *)right;
    int64_t av = srch_value(a, leader_metric);
    int64_t bv = srch_value(b, leader_metric);
    if (av != bv) return av > bv ? -1 : 1;
    return strcmp(a->eid, b->eid);
}

Employee **srch_filter(const Registry *registry, const FilterSpec *spec, int *count) {
    int total = 0;
    for (const EmpNode *node = registry->head; node != NULL; node = node->next) {
        if (srch_matches(&node->emp, spec)) total++;
    }
    if (total == 0) { *count = 0; return NULL; }
    Employee **rows = (Employee **)malloc((size_t)total * sizeof(Employee *));
    if (rows == NULL) { *count = 0; return NULL; }
    int at = 0;
    for (EmpNode *node = registry->head; node != NULL; node = node->next) {
        if (srch_matches(&node->emp, spec)) rows[at++] = &node->emp;
    }
    qsort(rows, (size_t)total, sizeof(Employee *), cmp_filter);
    *count = total;
    return rows;
}

Employee **srch_leader(const Registry *registry, const LeaderSpec *spec, int *count) {
    int total = registry->count;
    if (total == 0) { *count = 0; return NULL; }
    Employee **rows = (Employee **)malloc((size_t)total * sizeof(Employee *));
    if (rows == NULL) { *count = 0; return NULL; }
    int at = 0;
    for (EmpNode *node = registry->head; node != NULL; node = node->next) rows[at++] = &node->emp;
    snprintf(leader_metric, sizeof(leader_metric), "%s", spec->metric);
    qsort(rows, (size_t)total, sizeof(Employee *), cmp_leader);
    if (spec->top < total) total = (int)spec->top;
    *count = total;
    return rows;
}

void srch_free(Employee **rows) { free(rows); }
