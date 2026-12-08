#include "common.h"

static StatusCode report_cmd(Engine *engine, const Token *token) {
    static const char *const allowed[] = {"mode", "id", "role", "min_skill", "max_salary",
        "max_load", "min_perf", "top", "metric"};
    if (!lex_only_keys(token, allowed, 9)) return ST_SYNTAX;
    const char *mode = lex_get(token, "mode");
    if (mode == NULL) return ST_BAD_ARG;
    int extras = token->nkeys - 1;
    if (strcmp(mode, "summary") == 0) {
        if (extras != 0) return ST_SYNTAX;
        if (!engine->state.initialized) return ST_STATE;
        return met_summary(&engine->state);
    }
    if (strcmp(mode, "employee") == 0) {
        if (extras != 1 || !lex_has(token, "id")) return ST_BAD_ARG;
        const char *eid = lex_get(token, "id");
        if (!lex_id(eid)) return ST_BAD_ARG;
        if (!engine->state.initialized) return ST_STATE;
        Employee *employee = reg_get(&engine->state.registry, eid);
        if (employee == NULL) return ST_NOT_FOUND;
        return met_employee(employee);
    }
    if (strcmp(mode, "filter") == 0) {
        FilterSpec spec;
        memset(&spec, 0, sizeof(spec));
        const char *role = lex_get(token, "role");
        if (role != NULL) {
            if (!lex_role(role)) return ST_BAD_ARG;
            spec.has_role = true;
            snprintf(spec.role, sizeof(spec.role), "%s", role);
        }
        int64_t value = 0;
        const char *text = lex_get(token, "min_skill");
        if (text != NULL) {
            if (!lex_int(text, 0, 100, &value)) return ST_RANGE;
            spec.has_min_skill = true;
            spec.min_skill = value;
        }
        text = lex_get(token, "max_salary");
        if (text != NULL) {
            if (!lex_int(text, 10, 1000, &value)) return ST_RANGE;
            spec.has_max_salary = true;
            spec.max_salary = value;
        }
        text = lex_get(token, "max_load");
        if (text != NULL) {
            if (!lex_int(text, 0, 100, &value)) return ST_RANGE;
            spec.has_max_load = true;
            spec.max_load = value;
        }
        text = lex_get(token, "min_perf");
        if (text != NULL) {
            if (!lex_int(text, 0, 100, &value)) return ST_RANGE;
            spec.has_min_perf = true;
            spec.min_perf = value;
        }
        if (!engine->state.initialized) return ST_STATE;
        int count = 0;
        Employee **rows = srch_filter(&engine->state.registry, &spec, &count);
        StatusCode status = met_filter(rows, count);
        srch_free(rows);
        return status;
    }
    if (strcmp(mode, "leader") == 0) {
        if (extras > 2) return ST_BAD_ARG;
        for (int i = 0; i < token->nkeys; i++) {
            const char *key = token->keys[i];
            if (strcmp(key, "mode") != 0 && strcmp(key, "top") != 0 && strcmp(key, "metric") != 0) {
                return ST_BAD_ARG;
            }
        }
        LeaderSpec spec;
        spec.top = 5;
        snprintf(spec.metric, sizeof(spec.metric), "%s", "skill");
        const char *top = lex_get(token, "top");
        if (top != NULL && !lex_int(top, 1, 20, &spec.top)) return ST_RANGE;
        const char *metric = lex_get(token, "metric");
        if (metric != NULL) {
            if (strcmp(metric, "skill") != 0 && strcmp(metric, "perf") != 0 && strcmp(metric, "sat") != 0) {
                return ST_BAD_ARG;
            }
            snprintf(spec.metric, sizeof(spec.metric), "%s", metric);
        }
        if (!engine->state.initialized) return ST_STATE;
        int count = 0;
        Employee **rows = srch_leader(&engine->state.registry, &spec, &count);
        StatusCode status = met_leader(rows, count, &spec);
        srch_free(rows);
        return status;
    }
    return ST_BAD_ARG;
}

static StatusCode dispatch(Engine *engine, const Token *token) {
    static const char *const init_keys[] = {"budget", "capacity"};
    static const char *const hire_keys[] = {"id", "role", "skill", "salary"};
    static const char *const train_keys[] = {"id", "points"};
    static const char *const assign_keys[] = {"id", "task", "load"};
    static const char *const review_keys[] = {"id", "rating"};
    static const char *const rollback_keys[] = {"steps"};
    if (strcmp(token->command, "INIT") == 0) {
        if (!lex_only_keys(token, init_keys, 2)) return ST_SYNTAX;
        if (!lex_require_keys(token, init_keys, 2)) return ST_BAD_ARG;
        int64_t budget = 0, capacity = 0;
        if (!lex_int(lex_get(token, "budget"), 100, 999999, &budget) ||
            !lex_int(lex_get(token, "capacity"), 1, 500, &capacity)) return ST_RANGE;
        return ops_init(engine, budget, capacity);
    }
    if (strcmp(token->command, "HIRE") == 0) {
        if (!lex_only_keys(token, hire_keys, 4)) return ST_SYNTAX;
        if (!lex_require_keys(token, hire_keys, 4)) return ST_BAD_ARG;
        const char *eid = lex_get(token, "id");
        const char *role = lex_get(token, "role");
        if (!lex_id(eid) || !lex_role(role)) return ST_BAD_ARG;
        int64_t skill = 0, salary = 0;
        if (!lex_int(lex_get(token, "skill"), 0, 100, &skill) ||
            !lex_int(lex_get(token, "salary"), 10, 1000, &salary)) return ST_RANGE;
        return ops_hire(engine, eid, role, skill, salary);
    }
    if (strcmp(token->command, "TRAIN") == 0) {
        if (!lex_only_keys(token, train_keys, 2)) return ST_SYNTAX;
        if (!lex_require_keys(token, train_keys, 2)) return ST_BAD_ARG;
        const char *eid = lex_get(token, "id");
        if (!lex_id(eid)) return ST_BAD_ARG;
        int64_t points = 0;
        if (!lex_int(lex_get(token, "points"), 1, 20, &points)) return ST_RANGE;
        return ops_train(engine, eid, points);
    }
    if (strcmp(token->command, "ASSIGN") == 0) {
        if (!lex_only_keys(token, assign_keys, 3)) return ST_SYNTAX;
        if (!lex_require_keys(token, assign_keys, 3)) return ST_BAD_ARG;
        const char *eid = lex_get(token, "id");
        const char *task = lex_get(token, "task");
        if (!lex_id(eid) || !lex_task(task)) return ST_BAD_ARG;
        int64_t load = 0;
        if (!lex_int(lex_get(token, "load"), 0, 100, &load)) return ST_RANGE;
        return ops_assign(engine, eid, task, load);
    }
    if (strcmp(token->command, "REVIEW") == 0) {
        if (!lex_only_keys(token, review_keys, 2)) return ST_SYNTAX;
        if (!lex_require_keys(token, review_keys, 2)) return ST_BAD_ARG;
        const char *eid = lex_get(token, "id");
        if (!lex_id(eid)) return ST_BAD_ARG;
        int64_t rating = 0;
        if (!lex_int(lex_get(token, "rating"), 0, 100, &rating)) return ST_RANGE;
        return ops_review(engine, eid, rating);
    }
    if (strcmp(token->command, "ROLLBACK") == 0) {
        if (!lex_only_keys(token, rollback_keys, 1)) return ST_SYNTAX;
        if (!lex_require_keys(token, rollback_keys, 1)) return ST_BAD_ARG;
        int64_t steps = 0;
        if (!lex_int(lex_get(token, "steps"), 1, 50, &steps)) return ST_RANGE;
        return ops_rollback(engine, steps);
    }
    if (strcmp(token->command, "REPORT") == 0) return report_cmd(engine, token);
    return ST_SYNTAX;
}

int main(void) {
    Engine engine;
    engine_init(&engine);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed = lex_parse(line);
        if (parsed.kind == LINE_BLANK) continue;
        if (parsed.kind == LINE_ERROR) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(parsed.token.command, "EXIT") == 0) {
            if (parsed.token.nkeys > 0) printf("ERR SYNTAX\n");
            break;
        }
        StatusCode status = dispatch(&engine, &parsed.token);
        if (status != ST_OK) printf("ERR %s\n", status_text(status));
    }
    engine_free(&engine);
    return 0;
}
