#include "common.h"

static int compare_score(const void *left, const void *right) {
    int64_t first = *(const int64_t *)left;
    int64_t second = *(const int64_t *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

void met_route_line(const Route *route, char *buf, size_t size) {
    snprintf(buf, size,
             "ROUTE id=%s mode=%s dist=%" PRId64 " dur=%" PRId64 " cost=%" PRId64
             " score=%" PRId64,
             route->id, dom_mode_name(route->mode), route->dist_m, route->dur_min,
             route->cost_cents, dom_efficiency(route));
}

int64_t met_mean(const int64_t *scores, int count) {
    int index = 0;
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (index = 0; index < count; index += 1) {
        total += scores[index];
    }
    return total / (int64_t)count;
}

int64_t met_median(int64_t *scores, int count) {
    int middle = 0;
    if (count <= 0) {
        return 0;
    }
    qsort(scores, (size_t)count, sizeof(int64_t), compare_score);
    middle = count / 2;
    if (count % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

int64_t met_percentile(int64_t *scores, int count, int pct) {
    int64_t span = 0;
    int64_t index = 0;
    if (count <= 0) {
        return 0;
    }
    qsort(scores, (size_t)count, sizeof(int64_t), compare_score);
    span = (int64_t)count - 1;
    index = (span * (int64_t)pct) / 100;
    return scores[(int)index];
}

static void report_line(const Registry *reg, Lines *lines) {
    Route *rows = NULL;
    int count = 0;
    int index = 0;
    int64_t *scores = NULL;
    int64_t dist = 0;
    int64_t dur = 0;
    int64_t cost = 0;
    char buf[512];
    char modes[256];
    if (!reg_ordered(reg, &rows, &count)) {
        lines_push(lines, "ERR BAD_ARG");
        return;
    }
    if (count > 0) {
        scores = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
        if (scores == NULL) {
            free(rows);
            lines_push(lines, "ERR BAD_ARG");
            return;
        }
        for (index = 0; index < count; index += 1) {
            scores[index] = dom_efficiency(&rows[index]);
        }
    }
    reg_totals(reg, &dist, &dur, &cost);
    snprintf(buf, sizeof(buf),
             "REPORT count=%d dist=%" PRId64 " dur=%" PRId64 " cost=%" PRId64
             " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64,
             count, dist, dur, cost, met_mean(scores, count),
             met_median(scores, count), met_percentile(scores, count, 90));
    lines_push(lines, buf);
    snprintf(modes, sizeof(modes), "MODES BUS=%" PRId64 " TRAIN=%" PRId64 " CAR=%" PRId64
             " WALK=%" PRId64 " BIKE=%" PRId64,
             reg_mode_count(reg, 0), reg_mode_count(reg, 1), reg_mode_count(reg, 2),
             reg_mode_count(reg, 3), reg_mode_count(reg, 4));
    lines_push(lines, modes);
    free(scores);
    free(rows);
}

void met_report(const Registry *reg, Lines *lines) {
    report_line(reg, lines);
}

void met_inspect(const Registry *reg, const char *rid, Lines *lines) {
    Route *route = reg_find((Registry *)reg, rid);
    char buf[256];
    if (route == NULL) {
        lines_push(lines, "ERR NOT_FOUND");
        return;
    }
    met_route_line(route, buf, sizeof(buf));
    lines_push(lines, buf);
}
