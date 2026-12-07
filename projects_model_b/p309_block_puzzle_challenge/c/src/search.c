#include "common.h"

static bool run_before(const Run *left, const Run *right, const char *field, bool ascending) {
    if (strcmp(field, "status") == 0) {
        int comparison = strcmp(left->status, right->status);
        if (comparison != 0) {
            return ascending ? comparison < 0 : comparison > 0;
        }
        return left->id < right->id;
    }
    int64_t a = left->id;
    int64_t b = right->id;
    if (strcmp(field, "score") == 0) {
        a = left->score;
        b = right->score;
    } else if (strcmp(field, "level") == 0) {
        a = left->level;
        b = right->level;
    } else if (strcmp(field, "lines") == 0) {
        a = left->lines;
        b = right->lines;
    }
    if (a != b) {
        return ascending ? a < b : a > b;
    }
    return left->id < right->id;
}

StatusCode srch_query(Registry *registry, const Args *args, Lines *lines) {
    static const char *const allowed[] = {
        "level", "status", "min_score", "sort", "order", "limit"
    };
    static const char *const status_choices[] = {
        "active", "complete", "stuck", "abandoned"
    };
    static const char *const sort_choices[] = {"id", "score", "level", "lines", "status"};
    static const char *const order_choices[] = {"asc", "desc"};
    bool has_level = false;
    bool has_status = false;
    bool has_min = false;
    bool present = false;
    int64_t level = 0;
    int64_t min_score = 0;
    int64_t limit = 50;
    char status_text[16] = "";
    char sort[16] = "";
    char order[16] = "";
    bool ascending;
    Run *selected[MAX_RUNS];
    int count = 0;
    int index;
    int slot;
    int shown;
    StatusCode status = lex_ensure_keys(args, allowed, 6);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "level", false, 0, 1, 5, &level, &has_level);
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(args, "status", status_choices, 4, false, status_text);
    if (status != ST_OK) {
        return status;
    }
    has_status = status_text[0] != '\0';
    status = lex_int(args, "min_score", false, 0, 0, INT64_MAX, &min_score, &has_min);
    if (status != ST_OK) {
        return status;
    }
    status = lex_enum(args, "sort", sort_choices, 5, false, sort);
    if (status != ST_OK) {
        return status;
    }
    if (sort[0] == '\0') {
        strcpy(sort, "id");
    }
    status = lex_enum(args, "order", order_choices, 2, false, order);
    if (status != ST_OK) {
        return status;
    }
    if (order[0] == '\0') {
        strcpy(order, "asc");
    }
    status = lex_int(args, "limit", false, 50, 1, 50, &limit, &present);
    if (status != ST_OK) {
        return status;
    }
    ascending = strcmp(order, "asc") == 0;
    for (index = 0; index < registry->count; index++) {
        Run *run = reg_at(registry, index);
        if (has_level && run->level != level) {
            continue;
        }
        if (has_status && strcmp(run->status, status_text) != 0) {
            continue;
        }
        if (has_min && run->score < min_score) {
            continue;
        }
        selected[count++] = run;
    }
    for (index = 0; index < count - 1; index++) {
        int best = index;
        for (slot = index + 1; slot < count; slot++) {
            if (run_before(selected[slot], selected[best], sort, ascending)) {
                best = slot;
            }
        }
        if (best != index) {
            Run *swap = selected[index];
            selected[index] = selected[best];
            selected[best] = swap;
        }
    }
    shown = count < (int)limit ? count : (int)limit;
    for (index = 0; index < shown; index++) {
        Run *run = selected[index];
        lines_add(lines, "RUN id=%" PRId64 " level=%" PRId64 " status=%s"
                  " score=%" PRId64 " lines=%" PRId64 " moves=%" PRId64
                  " target=%" PRId64, run->id, run->level, run->status,
                  run->score, run->lines, run->moves, run->target);
    }
    lines_add(lines, "END count=%d total=%d", shown, reg_total(registry));
    return ST_OK;
}

static bool leader_before(const Run *left, const Run *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->lines != right->lines) {
        return left->lines > right->lines;
    }
    return left->id < right->id;
}

int srch_leaderboard(Registry *registry, bool has_level, int64_t level, int limit,
                     Run **output, int capacity) {
    Run *candidates[MAX_RUNS];
    int count = 0;
    int index;
    int slot;
    int shown;
    for (index = 0; index < registry->count; index++) {
        Run *run = reg_at(registry, index);
        if (has_level && run->level != level) {
            continue;
        }
        if (strcmp(run->status, "active") == 0) {
            continue;
        }
        candidates[count++] = run;
    }
    for (index = 0; index < count - 1; index++) {
        int best = index;
        for (slot = index + 1; slot < count; slot++) {
            if (leader_before(candidates[slot], candidates[best])) {
                best = slot;
            }
        }
        if (best != index) {
            Run *swap = candidates[index];
            candidates[index] = candidates[best];
            candidates[best] = swap;
        }
    }
    shown = count < limit ? count : limit;
    if (shown > capacity) {
        shown = capacity;
    }
    for (index = 0; index < shown; index++) {
        output[index] = candidates[index];
    }
    return shown;
}
