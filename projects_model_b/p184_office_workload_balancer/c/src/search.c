#include "common.h"

static int compare_ranked(const void *left, const void *right) {
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->value != b->value) return a->value > b->value ? -1 : 1;
    return strcmp(a->employee->emp_id, b->employee->emp_id);
}

static int64_t metric_value(const Employee *employee, int64_t load, const char *metric) {
    int64_t util = dom_utilization(load, employee->capacity);
    if (strcmp(metric, "load") == 0) return load;
    if (strcmp(metric, "util") == 0) return util;
    return employee->skill * 100 + (10000 - llabs(util - 5000)) / 2;
}

static StatusCode optional_int(const Args *args, const char *key, int64_t fallback, int64_t *value) {
    if (!lex_has(args, key)) {
        *value = fallback;
        return ST_OK;
    }
    return lex_int(lex_get(args, key), 0, 1000000, value);
}

StatusCode srch_filter(const Registry *registry, const Args *args, OutBuf *out) {
    static const char *const allowed[] = {"capacity_min", "skill_min", "load_max"};
    const Employee *sorted[MAX_EMPLOYEES];
    const Employee *matches[MAX_EMPLOYEES];
    int64_t loads[MAX_EMPLOYEES];
    int64_t capacity_min;
    int64_t skill_min;
    int64_t load_max;
    int count;
    int matched = 0;
    int index;
    StatusCode status;
    status = lex_reject_extra(args, allowed, 3);
    if (status != ST_OK) return status;
    status = optional_int(args, "capacity_min", 0, &capacity_min);
    if (status != ST_OK) return status;
    status = optional_int(args, "skill_min", 0, &skill_min);
    if (status != ST_OK) return status;
    status = optional_int(args, "load_max", 1000000, &load_max);
    if (status != ST_OK) return status;
    count = reg_sorted_employees(registry, sorted, MAX_EMPLOYEES);
    for (index = 0; index < count; ++index) {
        int64_t load = reg_load(registry, sorted[index]->emp_id);
        if (sorted[index]->capacity >= capacity_min && sorted[index]->skill >= skill_min &&
            load <= load_max) {
            matches[matched] = sorted[index];
            loads[matched] = load;
            matched += 1;
        }
    }
    out_add(out, "OK FILTER matched=%d", matched);
    for (index = 0; index < matched; ++index) {
        char line[OUT_WIDTH];
        met_employee(matches[index], loads[index], line, sizeof(line));
        out_add(out, "%s", line);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const Args *args, OutBuf *out) {
    static const char *const allowed[] = {"top", "metric"};
    const Employee *sorted[MAX_EMPLOYEES];
    Ranked ranked[MAX_EMPLOYEES];
    int64_t loads[MAX_EMPLOYEES];
    char metric[16];
    int64_t top;
    int count;
    int index;
    int rows;
    char summary[OUT_WIDTH];
    StatusCode status;
    status = lex_reject_extra(args, allowed, 2);
    if (status != ST_OK) return status;
    if (!lex_has(args, "top") || !lex_has(args, "metric")) return ST_SYNTAX;
    status = lex_int(lex_get(args, "top"), 1, 100, &top);
    if (status != ST_OK) return status;
    snprintf(metric, sizeof(metric), "%s", lex_get(args, "metric"));
    for (index = 0; metric[index] != '\0'; ++index) {
        metric[index] = (char)tolower((unsigned char)metric[index]);
    }
    if (strcmp(metric, "load") != 0 && strcmp(metric, "util") != 0 && strcmp(metric, "score") != 0) {
        return ST_ARG;
    }
    if (registry->emp_count == 0) return ST_EMPTY;
    count = reg_sorted_employees(registry, sorted, MAX_EMPLOYEES);
    for (index = 0; index < count; ++index) {
        int64_t load = reg_load(registry, sorted[index]->emp_id);
        loads[index] = load;
        ranked[index].employee = sorted[index];
        ranked[index].load = load;
        ranked[index].value = metric_value(sorted[index], load, metric);
    }
    qsort(ranked, (size_t)count, sizeof(Ranked), compare_ranked);
    rows = (int)top < count ? (int)top : count;
    met_summary(registry, loads, count, summary, sizeof(summary));
    out_add(out, "%s", summary);
    out_add(out, "METRIC name=%s top=%d", metric, rows);
    for (index = 0; index < rows; ++index) {
        const Employee *employee = ranked[index].employee;
        out_add(out, "RANK %d emp=%s name=%s load=%" PRId64 " util=%" PRId64 " score=%" PRId64,
                index + 1, employee->emp_id, employee->name, ranked[index].load,
                dom_utilization(ranked[index].load, employee->capacity), ranked[index].value);
    }
    return ST_OK;
}
