#include "common.h"

static int one_id(const Parsed *parsed, const char **rid) {
    if (parsed->npos != 1) {
        return cli_fail("SYNTAX");
    }
    return lex_id(parsed->positionals[0], rid);
}

static int numeric_field(const char *raw, int64_t low, int64_t high, int64_t *out) {
    return lex_uint(raw, low, high, out);
}

int ops_register(Registry *registry, Journal *journal, const Parsed *parsed,
                 char *out, size_t capacity) {
    static const char *required[] = {"mode", "distance", "traffic", "cost"};
    const char *rid = NULL;
    if (one_id(parsed, &rid) != 0 || lex_require(parsed, required, 4) != 0) {
        return -1;
    }
    if (reg_has(registry, rid)) {
        return cli_fail("DUP_ID");
    }
    int64_t distance;
    int64_t traffic;
    int64_t cost;
    if (numeric_field(lex_field(parsed, "distance"), 1, 10000000LL, &distance) != 0 ||
        numeric_field(lex_field(parsed, "traffic"), 0, 100, &traffic) != 0 ||
        numeric_field(lex_field(parsed, "cost"), 0, 1000000000LL, &cost) != 0) {
        return -1;
    }
    Route route;
    if (dom_build(rid, lex_field(parsed, "mode"), distance, traffic, cost, &route) != 0) {
        return -1;
    }
    if (jrn_record(journal, 0, NULL, rid) != 0 || reg_put(registry, &route) != 0) {
        return -1;
    }
    snprintf(out, capacity, "OK REGISTER id=%s", rid);
    return 0;
}

int ops_update(Registry *registry, Journal *journal, const Parsed *parsed,
               char *out, size_t capacity) {
    const char *rid = NULL;
    if (one_id(parsed, &rid) != 0) {
        return -1;
    }
    if (parsed->nfields == 0) {
        return cli_fail("SYNTAX");
    }
    for (size_t index = 0; index < parsed->nfields; ++index) {
        const char *key = parsed->keys[index];
        if (strcmp(key, "mode") != 0 && strcmp(key, "distance") != 0 &&
            strcmp(key, "traffic") != 0 && strcmp(key, "cost") != 0) {
            return cli_fail("BAD_ARGS");
        }
    }
    const Route *current = reg_get(registry, rid);
    if (current == NULL) {
        return cli_fail("NOT_FOUND");
    }
    const char *mode = lex_field(parsed, "mode");
    const char *distance_raw = lex_field(parsed, "distance");
    const char *traffic_raw = lex_field(parsed, "traffic");
    const char *cost_raw = lex_field(parsed, "cost");
    Route updated = *current;
    if (mode != NULL) {
        char mode_value[5];
        if (dom_parse_mode(mode, mode_value) != 0) {
            return -1;
        }
        strcpy(updated.mode, mode_value);
    }
    if (distance_raw != NULL &&
        numeric_field(distance_raw, 1, 10000000LL, &updated.distance) != 0) {
        return -1;
    }
    if (traffic_raw != NULL &&
        numeric_field(traffic_raw, 0, 100, &updated.traffic) != 0) {
        return -1;
    }
    if (cost_raw != NULL &&
        numeric_field(cost_raw, 0, 1000000000LL, &updated.cost) != 0) {
        return -1;
    }
    if (jrn_record(journal, 1, current, rid) != 0 ||
        reg_put(registry, &updated) != 0) {
        return -1;
    }
    snprintf(out, capacity, "OK UPDATE id=%s", rid);
    return 0;
}

int ops_remove(Registry *registry, Journal *journal, const Parsed *parsed,
               char *out, size_t capacity) {
    if (parsed->nfields != 0) {
        return cli_fail("SYNTAX");
    }
    const char *rid = NULL;
    if (one_id(parsed, &rid) != 0) {
        return -1;
    }
    const Route *current = reg_get(registry, rid);
    if (current == NULL) {
        return cli_fail("NOT_FOUND");
    }
    if (jrn_record(journal, 2, current, rid) != 0) {
        return -1;
    }
    reg_remove(registry, rid);
    snprintf(out, capacity, "OK REMOVE id=%s", rid);
    return 0;
}

int ops_inspect(Registry *registry, const Parsed *parsed, char *out,
                size_t capacity) {
    if (parsed->nfields != 0) {
        return cli_fail("SYNTAX");
    }
    const char *rid = NULL;
    if (one_id(parsed, &rid) != 0) {
        return -1;
    }
    const Route *current = reg_get(registry, rid);
    if (current == NULL) {
        return cli_fail("NOT_FOUND");
    }
    return dom_render(current, -1, out, capacity);
}

int ops_plan(Registry *registry, const Parsed *parsed, char *out,
             size_t capacity) {
    static const char *allowed[] = {"budget", "mode", "maxdistance", "maxtraffic", "limit"};
    if (parsed->npos != 0) {
        return cli_fail("SYNTAX");
    }
    for (size_t index = 0; index < parsed->nfields; ++index) {
        bool known = false;
        for (size_t check = 0; check < 5; ++check) {
            if (strcmp(parsed->keys[index], allowed[check]) == 0) {
                known = true;
            }
        }
        if (!known) {
            return cli_fail("BAD_ARGS");
        }
    }
    const char *budget_raw = lex_field(parsed, "budget");
    if (budget_raw == NULL) {
        return cli_fail("SYNTAX");
    }
    int64_t budget;
    if (lex_uint(budget_raw, 0, 1000000000LL, &budget) != 0) {
        return -1;
    }
    bool has_mode = false;
    char mode[5] = "";
    const char *mode_raw = lex_field(parsed, "mode");
    if (mode_raw != NULL) {
        has_mode = true;
        if (dom_parse_mode(mode_raw, mode) != 0) {
            return -1;
        }
    }
    int64_t maxdistance = 10000000LL;
    int64_t maxtraffic = 100;
    int64_t limit = 5;
    const char *distance_raw = lex_field(parsed, "maxdistance");
    const char *traffic_raw = lex_field(parsed, "maxtraffic");
    const char *limit_raw = lex_field(parsed, "limit");
    if (distance_raw != NULL &&
        numeric_field(distance_raw, 0, 10000000LL, &maxdistance) != 0) {
        return -1;
    }
    if (traffic_raw != NULL &&
        numeric_field(traffic_raw, 0, 100, &maxtraffic) != 0) {
        return -1;
    }
    if (limit_raw != NULL &&
        numeric_field(limit_raw, 1, PLAN_LIMIT_MAX, &limit) != 0) {
        return -1;
    }
    size_t route_count = 0;
    Route *routes = reg_snapshot(registry, &route_count);
    if (route_count > 0 && routes == NULL) {
        return -1;
    }
    PlanResult result;
    if (srch_select(routes, route_count, budget, has_mode, mode,
                    maxdistance, maxtraffic, limit, &result) != 0) {
        free(routes);
        return -1;
    }
    free(routes);
    return srch_render(&result, budget, out, capacity);
}

int ops_rollback(Registry *registry, Journal *journal, const Parsed *parsed,
                 char *out, size_t capacity) {
    if (parsed->nfields != 0 || parsed->npos != 1) {
        return cli_fail("SYNTAX");
    }
    int64_t steps;
    if (lex_uint(parsed->positionals[0], 0, 100000, &steps) != 0) {
        return -1;
    }
    int64_t done = jrn_rollback(journal, steps, registry);
    if (done < 0) {
        return -1;
    }
    snprintf(out, capacity, "OK ROLLBACK steps=%" PRId64 " remaining=%zu",
             done, jrn_depth(journal));
    return 0;
}

int ops_report(Registry *registry, char *out, size_t capacity) {
    size_t route_count = 0;
    Route *routes = reg_snapshot(registry, &route_count);
    if (route_count > 0 && routes == NULL) {
        return -1;
    }
    int status = met_report(routes, route_count, out, capacity);
    free(routes);
    return status;
}
