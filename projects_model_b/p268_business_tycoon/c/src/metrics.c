#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += values[index];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t ordered[STAFF_LIMIT];
    for (int index = 0; index < count; ++index) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int middle = count / 2;
    if ((count % 2) == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static void add_line(OutputLines *out, const char *line) {
    if (out->count < MAX_OUT_LINES) {
        snprintf(out->lines[out->count], OUT_LINE_SIZE, "%s", line);
        ++out->count;
    }
}

StatusCode met_report(const State *state, Registry *registry, int64_t capacity,
                      const char *role, const char *sort_key, int64_t top,
                      OutputLines *out) {
    Employee all[STAFF_LIMIT];
    int count = reg_collect(registry, all);
    int64_t skills[STAFF_LIMIT];
    int64_t salaries[STAFF_LIMIT];
    for (int index = 0; index < count; ++index) {
        skills[index] = all[index].skill;
        salaries[index] = all[index].salary;
    }
    int64_t profit = state->total_revenue - state->total_cost;
    char line[OUT_LINE_SIZE];
    snprintf(line, sizeof(line),
             "REPORT turn=%" PRId64 " capital=%" PRId64 " revenue=%" PRId64
             " cost=%" PRId64 " profit=%" PRId64 " staff=%d",
             state->turn, state->capital, state->total_revenue, state->total_cost,
             profit, count);
    add_line(out, line);
    snprintf(line, sizeof(line),
             "METRICS mean_skill=%" PRId64 " median_salary=%" PRId64
             " capacity=%" PRId64,
             met_mean(skills, count), met_median(salaries, count), capacity);
    add_line(out, line);
    if (role[0] != '\0') {
        snprintf(line, sizeof(line), "FILTER role=%s count=%d", role,
                 reg_role_count(registry, role));
        add_line(out, line);
    }
    Employee chosen[STAFF_LIMIT];
    int chosen_count = srch_leaderboard(all, count, role, sort_key, top, chosen);
    if (chosen_count == 0) {
        add_line(out, "EMPTY");
        return ST_OK;
    }
    for (int index = 0; index < chosen_count; ++index) {
        char canonical[128];
        dom_canonical(&chosen[index], canonical, sizeof(canonical));
        snprintf(line, sizeof(line), "EMP rank=%d %s", index + 1, canonical);
        add_line(out, line);
    }
    return ST_OK;
}
