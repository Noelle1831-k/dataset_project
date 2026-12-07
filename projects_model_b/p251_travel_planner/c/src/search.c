#include "common.h"

static int rank_cmp(const void *left, const void *right) {
    const Route *a = (const Route *)left;
    const Route *b = (const Route *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    if (a->minutes != b->minutes) {
        return a->minutes < b->minutes ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int cost_cmp(const void *left, const void *right) {
    const Route *a = (const Route *)left;
    const Route *b = (const Route *)right;
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    if (a->minutes != b->minutes) {
        return a->minutes < b->minutes ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_plan(Engine *engine, const Fields *fields, Lines *out) {
    static const char *KEYS[] = {"from", "to", "max_cost", "max_time", "n"};
    static const char *REQUIRED[] = {"from", "to"};
    char origin[MAX_CODE + 1];
    char dest[MAX_CODE + 1];
    char buf[256];
    char line[320];
    int64_t max_cost;
    int64_t max_time;
    int64_t limit;
    int count = 0;
    int taken;
    int index;
    Route *picks;
    StatusCode st;
    st = lex_allow_only(fields, KEYS, 5);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(fields, REQUIRED, 2);
    if (st != ST_OK) {
        return st;
    }
    st = lex_code(fields, "from", origin, sizeof origin);
    if (st != ST_OK) {
        return st;
    }
    st = lex_code(fields, "to", dest, sizeof dest);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "max_cost", 0, 100000000, false, 100000000, &max_cost);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "max_time", 0, 1000000, false, 1000000, &max_time);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "n", 1, 100, false, 10, &limit);
    if (st != ST_OK) {
        return st;
    }
    picks = (Route *)malloc((size_t)(reg_count(&engine->reg) + 1) * sizeof(Route));
    if (picks == NULL) {
        return ST_EMPTY;
    }
    for (index = 0; index < reg_count(&engine->reg); index++) {
        const Route *route = &engine->reg.items[index];
        if (strcmp(route->origin, origin) != 0 || strcmp(route->dest, dest) != 0) {
            continue;
        }
        if (route->cost > max_cost || route->minutes > max_time) {
            continue;
        }
        picks[count++] = *route;
    }
    if (count == 0) {
        free(picks);
        return lines_push(out, "EMPTY PLAN");
    }
    qsort(picks, (size_t)count, sizeof(Route), rank_cmp);
    taken = count;
    if ((int64_t)taken > limit) {
        taken = (int)limit;
    }
    snprintf(line, sizeof line, "PLAN %d", taken);
    st = lines_push(out, line);
    for (index = 0; index < taken && st == ST_OK; index++) {
        dom_item(&picks[index], buf, sizeof buf);
        snprintf(line, sizeof line, "PICK %d %s", index + 1, buf);
        st = lines_push(out, line);
    }
    free(picks);
    return st;
}

StatusCode srch_filter(Engine *engine, const Fields *fields, Lines *out) {
    static const char *KEYS[] = {"from", "to", "mode", "max_cost", "max_time",
                                 "min_score", "n"};
    char origin[MAX_CODE + 1];
    char dest[MAX_CODE + 1];
    char buf[256];
    char line[320];
    bool has_origin;
    bool has_dest;
    bool has_mode;
    Mode mode = MODE_CAR;
    int64_t max_cost;
    int64_t max_time;
    int64_t min_score;
    int64_t limit;
    int count = 0;
    int taken;
    int index;
    Route *hits;
    StatusCode st;
    st = lex_allow_only(fields, KEYS, 7);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_code(fields, "from", origin, &has_origin);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_code(fields, "to", dest, &has_dest);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_mode(fields, "mode", &mode, &has_mode);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "max_cost", 0, 100000000, false, 100000000, &max_cost);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "max_time", 0, 1000000, false, 1000000, &max_time);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "min_score", 0, 1000, false, 0, &min_score);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "n", 1, 100, false, 10, &limit);
    if (st != ST_OK) {
        return st;
    }
    hits = (Route *)malloc((size_t)(reg_count(&engine->reg) + 1) * sizeof(Route));
    if (hits == NULL) {
        return ST_EMPTY;
    }
    for (index = 0; index < reg_count(&engine->reg); index++) {
        const Route *route = &engine->reg.items[index];
        if (has_origin && strcmp(route->origin, origin) != 0) {
            continue;
        }
        if (has_dest && strcmp(route->dest, dest) != 0) {
            continue;
        }
        if (has_mode && route->mode != mode) {
            continue;
        }
        if (route->cost > max_cost || route->minutes > max_time) {
            continue;
        }
        if (route->score < min_score) {
            continue;
        }
        hits[count++] = *route;
    }
    if (count == 0) {
        free(hits);
        return lines_push(out, "EMPTY FILTER");
    }
    qsort(hits, (size_t)count, sizeof(Route), cost_cmp);
    taken = count;
    if ((int64_t)taken > limit) {
        taken = (int)limit;
    }
    snprintf(line, sizeof line, "FILTER %d", taken);
    st = lines_push(out, line);
    for (index = 0; index < taken && st == ST_OK; index++) {
        dom_item(&hits[index], buf, sizeof buf);
        snprintf(line, sizeof line, "ITEM %s", buf);
        st = lines_push(out, line);
    }
    free(hits);
    return st;
}

StatusCode srch_leaderboard(Engine *engine, const Fields *fields, Lines *out) {
    static const char *KEYS[] = {"n", "mode", "from", "to"};
    char origin[MAX_CODE + 1];
    char dest[MAX_CODE + 1];
    char line[320];
    bool has_mode;
    bool has_origin;
    bool has_dest;
    Mode mode = MODE_CAR;
    int64_t limit;
    int count = 0;
    int taken;
    int index;
    Route *hits;
    StatusCode st;
    st = lex_allow_only(fields, KEYS, 4);
    if (st != ST_OK) {
        return st;
    }
    st = lex_int(fields, "n", 1, 100, false, 10, &limit);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_mode(fields, "mode", &mode, &has_mode);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_code(fields, "from", origin, &has_origin);
    if (st != ST_OK) {
        return st;
    }
    st = lex_optional_code(fields, "to", dest, &has_dest);
    if (st != ST_OK) {
        return st;
    }
    hits = (Route *)malloc((size_t)(reg_count(&engine->reg) + 1) * sizeof(Route));
    if (hits == NULL) {
        return ST_EMPTY;
    }
    for (index = 0; index < reg_count(&engine->reg); index++) {
        const Route *route = &engine->reg.items[index];
        if (has_mode && route->mode != mode) {
            continue;
        }
        if (has_origin && strcmp(route->origin, origin) != 0) {
            continue;
        }
        if (has_dest && strcmp(route->dest, dest) != 0) {
            continue;
        }
        hits[count++] = *route;
    }
    if (count == 0) {
        free(hits);
        return lines_push(out, "EMPTY LEADERBOARD");
    }
    qsort(hits, (size_t)count, sizeof(Route), rank_cmp);
    taken = count;
    if ((int64_t)taken > limit) {
        taken = (int)limit;
    }
    snprintf(line, sizeof line, "LEADERBOARD %d", taken);
    st = lines_push(out, line);
    for (index = 0; index < taken && st == ST_OK; index++) {
        snprintf(line, sizeof line,
                 "RANK %d id=%s score=%" PRId64 " cost=%" PRId64 " time=%" PRId64,
                 index + 1, hits[index].id, hits[index].score, hits[index].cost,
                 hits[index].minutes);
        st = lines_push(out, line);
    }
    free(hits);
    return st;
}
