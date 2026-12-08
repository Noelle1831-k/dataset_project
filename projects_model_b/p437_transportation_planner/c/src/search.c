#include "common.h"

int srch_less(const Route *left, const Route *right, const char *mode) {
    int64_t score_left = 0;
    int64_t score_right = 0;
    if (strcmp(mode, "id") == 0) {
        return strcmp(left->id, right->id) < 0;
    }
    score_left = dom_efficiency(left);
    score_right = dom_efficiency(right);
    if (strcmp(mode, "dist") == 0 && left->dist_m != right->dist_m) {
        return left->dist_m > right->dist_m;
    }
    if (strcmp(mode, "dur") == 0 && left->dur_min != right->dur_min) {
        return left->dur_min < right->dur_min;
    }
    if (strcmp(mode, "cost") == 0 && left->cost_cents != right->cost_cents) {
        return left->cost_cents < right->cost_cents;
    }
    if (score_left != score_right) {
        return score_left > score_right;
    }
    if (left->dist_m != right->dist_m) {
        return left->dist_m > right->dist_m;
    }
    if (strcmp(mode, "dur") != 0 && strcmp(mode, "cost") != 0 &&
        left->dur_min != right->dur_min) {
        return left->dur_min < right->dur_min;
    }
    return strcmp(left->id, right->id) < 0;
}

int srch_matches(const Route *route, const ValueSet *values) {
    const char *mode = NULL;
    if (val_has(values, "mode")) {
        mode = val_text(values, "mode");
        if (dom_mode_index(mode) != route->mode) {
            return 0;
        }
    }
    if (val_has(values, "maxcost") && route->cost_cents > val_num(values, "maxcost")) {
        return 0;
    }
    if (val_has(values, "mindist") && route->dist_m < val_num(values, "mindist")) {
        return 0;
    }
    if (val_has(values, "minscore") && dom_efficiency(route) < val_num(values, "minscore")) {
        return 0;
    }
    return 1;
}

static void sort_routes(Route *routes, int count, const char *mode) {
    int index = 0;
    for (index = 1; index < count; index += 1) {
        Route key = routes[index];
        int slot = index - 1;
        while (slot >= 0 && srch_less(&key, &routes[slot], mode)) {
            routes[slot + 1] = routes[slot];
            slot -= 1;
        }
        routes[slot + 1] = key;
    }
}

void srch_filter(const Registry *reg, const ValueSet *values, Lines *lines) {
    Route *rows = NULL;
    int count = 0;
    int kept = 0;
    int index = 0;
    const char *order = val_has(values, "sort") ? val_text(values, "sort") : "score";
    char buf[256];
    if (!reg_ordered(reg, &rows, &count)) {
        lines_push(lines, "ERR BAD_ARG");
        return;
    }
    kept = 0;
    for (index = 0; index < count; index += 1) {
        if (srch_matches(&rows[index], values)) {
            if (kept != index) {
                rows[kept] = rows[index];
            }
            kept += 1;
        }
    }
    sort_routes(rows, kept, order);
    if (val_has(values, "k")) {
        int64_t limit = val_num(values, "k");
        if (limit < kept) {
            kept = (int)limit;
        }
    }
    snprintf(buf, sizeof(buf), "FILTER count=%d", kept);
    lines_push(lines, buf);
    for (index = 0; index < kept; index += 1) {
        met_route_line(&rows[index], buf, sizeof(buf));
        lines_push(lines, buf);
    }
    free(rows);
}

void srch_rank(const Registry *reg, const ValueSet *values, Lines *lines) {
    Route *rows = NULL;
    int count = 0;
    int kept = 0;
    int index = 0;
    char buf[256];
    if (!reg_ordered(reg, &rows, &count)) {
        lines_push(lines, "ERR BAD_ARG");
        return;
    }
    kept = 0;
    for (index = 0; index < count; index += 1) {
        if (val_has(values, "mode")) {
            if (dom_mode_index(val_text(values, "mode")) != rows[index].mode) {
                continue;
            }
        }
        if (kept != index) {
            rows[kept] = rows[index];
        }
        kept += 1;
    }
    sort_routes(rows, kept, "score");
    if (val_has(values, "k")) {
        int64_t limit = val_num(values, "k");
        if (limit < kept) {
            kept = (int)limit;
        }
    } else if (kept > 5) {
        kept = 5;
    }
    snprintf(buf, sizeof(buf), "RANK count=%d", kept);
    lines_push(lines, buf);
    for (index = 0; index < kept; index += 1) {
        snprintf(buf, sizeof(buf), "RANKED rank=%d id=%s mode=%s score=%" PRId64, index + 1,
                 rows[index].id, dom_mode_name(rows[index].mode),
                 dom_efficiency(&rows[index]));
        lines_push(lines, buf);
    }
    free(rows);
}
