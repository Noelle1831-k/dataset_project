#include "common.h"

static int compare_rank(const void *left_raw, const void *right_raw) {
    const Route *left = (const Route *)left_raw;
    const Route *right = (const Route *)right_raw;
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score < right_score) {
        return -1;
    }
    if (left_score > right_score) {
        return 1;
    }
    return strcmp(left->rid, right->rid);
}

int srch_select(const Route *routes, size_t count, int64_t budget,
                bool has_mode, const char *mode, int64_t maxdistance,
                int64_t maxtraffic, int64_t limit, PlanResult *result) {
    result->eligible_count = 0;
    result->chosen_count = 0;
    if (count == 0) {
        return 0;
    }
    Route *eligible = (Route *)malloc(count * sizeof(Route));
    if (eligible == NULL) {
        return cli_fail("INTERNAL");
    }
    size_t chosen_total = 0;
    for (size_t index = 0; index < count; ++index) {
        const Route *route = &routes[index];
        if (route->cost > budget || (has_mode && strcmp(route->mode, mode) != 0)) {
            continue;
        }
        if (route->distance > maxdistance || route->traffic > maxtraffic) {
            continue;
        }
        eligible[chosen_total++] = *route;
    }
    qsort(eligible, chosen_total, sizeof(Route), compare_rank);
    result->eligible_count = chosen_total;
    size_t shown = chosen_total < (size_t)limit ? chosen_total : (size_t)limit;
    if (shown > PLAN_LIMIT_MAX) {
        shown = PLAN_LIMIT_MAX;
    }
    for (size_t index = 0; index < shown; ++index) {
        result->chosen[index] = eligible[index];
    }
    result->chosen_count = shown;
    free(eligible);
    return 0;
}

int srch_render(const PlanResult *result, int64_t budget, char *out,
                size_t capacity) {
    int used = snprintf(out, capacity,
                        "PLAN eligible=%zu shown=%zu budget=%" PRId64,
                        result->eligible_count, result->chosen_count, budget);
    if (used < 0 || (size_t)used >= capacity) {
        return cli_fail("INTERNAL");
    }
    for (size_t index = 0; index < result->chosen_count; ++index) {
        char line[512];
        if (dom_render(&result->chosen[index], (int64_t)index + 1,
                       line, sizeof(line)) != 0) {
            return -1;
        }
        size_t available = capacity - (size_t)used;
        int added = snprintf(out + used, available, "\n%s", line);
        if (added < 0 || (size_t)added >= available) {
            return cli_fail("INTERNAL");
        }
        used += added;
    }
    return 0;
}
