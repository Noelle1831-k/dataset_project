#include "common.h"

void lines_init(Lines *lines) {
    lines->rows = NULL;
    lines->count = 0;
    lines->cap = 0;
}

void lines_free(Lines *lines) {
    int index;
    for (index = 0; index < lines->count; index++) {
        free(lines->rows[index]);
    }
    free(lines->rows);
    lines->rows = NULL;
    lines->count = 0;
    lines->cap = 0;
}

StatusCode lines_push(Lines *lines, const char *text) {
    char *copy;
    size_t len;
    if (lines->count >= lines->cap) {
        int cap = lines->cap == 0 ? 8 : lines->cap * 2;
        char **rows = (char **)realloc(lines->rows, (size_t)cap * sizeof(char *));
        if (rows == NULL) {
            return ST_EMPTY;
        }
        lines->rows = rows;
        lines->cap = cap;
    }
    len = strlen(text) + 1;
    copy = (char *)malloc(len);
    if (copy == NULL) {
        return ST_EMPTY;
    }
    memcpy(copy, text, len);
    lines->rows[lines->count] = copy;
    lines->count++;
    return ST_OK;
}

static int value_cmp(const void *left, const void *right) {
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

static int64_t median_of(const int64_t *ordered, int count) {
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static int64_t percentile_of(const int64_t *ordered, int count, int percent) {
    int index = (count * percent + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > count - 1) {
        index = count - 1;
    }
    return ordered[index];
}

StatusCode met_report(Engine *engine, const Fields *fields, Lines *out) {
    char line[640];
    char modes[96];
    int64_t counts[MODE_COUNT];
    int64_t sums[MODE_COUNT];
    int64_t total = 0;
    int64_t over_budget = 0;
    int64_t *costs;
    int count = reg_count(&engine->reg);
    int index;
    StatusCode st;
    st = lex_allow_only(fields, NULL, 0);
    if (st != ST_OK) {
        return st;
    }
    if (count == 0) {
        return lines_push(out, "EMPTY REPORT");
    }
    costs = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (costs == NULL) {
        return ST_EMPTY;
    }
    reg_mode_counts(&engine->reg, counts);
    for (index = 0; index < MODE_COUNT; index++) {
        sums[index] = 0;
    }
    for (index = 0; index < count; index++) {
        const Route *route = &engine->reg.items[index];
        costs[index] = route->cost;
        total += route->cost;
        over_budget += route->over;
        sums[(int)route->mode] += route->cost;
    }
    qsort(costs, (size_t)count, sizeof(int64_t), value_cmp);
    modes[0] = '\0';
    for (index = 0; index < MODE_COUNT; index++) {
        char part[32];
        if (counts[index] == 0) {
            continue;
        }
        snprintf(part, sizeof part, "%s%s:%" PRId64, modes[0] == '\0' ? "" : ",",
                 dom_mode_name((Mode)index), counts[index]);
        strcat(modes, part);
    }
    snprintf(line, sizeof line,
             "REPORT count=%d total_cost=%" PRId64 " mean_cost=%" PRId64
             " median_cost=%" PRId64 " p90_cost=%" PRId64 " min_cost=%" PRId64
             " max_cost=%" PRId64 " over_budget=%" PRId64 " modes=%s",
             count, total, total / count, median_of(costs, count),
             percentile_of(costs, count, 90), costs[0], costs[count - 1],
             over_budget, modes);
    st = lines_push(out, line);
    for (index = 0; index < MODE_COUNT && st == ST_OK; index++) {
        if (counts[index] == 0) {
            continue;
        }
        snprintf(line, sizeof line, "MODE %s count=%" PRId64 " mean_cost=%" PRId64,
                 dom_mode_name((Mode)index), counts[index], sums[index] / counts[index]);
        st = lines_push(out, line);
    }
    free(costs);
    return st;
}
