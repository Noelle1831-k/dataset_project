#include "common.h"

static const char *INIT_KEYS[] = {"name", "budget", "target"};
static const char *REGISTER_KEYS[] = {"id", "sector", "priority", "cost"};
static const char *ACT_KEYS[] = {"id", "amount"};
static const char *UNDO_KEYS[] = {"steps"};
static const char *EVAL_KEYS[] = {"id"};
static const char *QUERY_KEYS[] = {"sector", "min_score", "sort", "top"};

static StatusCode handle_init(Scenario *scenario, char tokens[][LEX_TOKEN_CAP], int count) {
    ArgList args;
    StatusCode status = lex_parse_args(tokens, count, INIT_KEYS, 3, &args);
    if (status != ST_OK) return status;
    if (!lex_required(&args, INIT_KEYS, 3)) return ST_BAD_ARG;
    const char *name = lex_get(&args, "name");
    if (!dom_valid_token(name, 16)) return ST_BAD_ARG;
    int64_t budget;
    int64_t target;
    status = lex_decode_int(lex_get(&args, "budget"), 0, 1000000, &budget);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_get(&args, "target"), 1, 1000, &target);
    if (status != ST_OK) return status;
    char line[128];
    status = ops_init(scenario, name, budget, target, line, sizeof(line));
    if (status == ST_OK) printf("%s\n", line);
    return status;
}

static StatusCode handle_register(Scenario *scenario, char tokens[][LEX_TOKEN_CAP], int count) {
    ArgList args;
    StatusCode status = lex_parse_args(tokens, count, REGISTER_KEYS, 4, &args);
    if (status != ST_OK) return status;
    if (!lex_required(&args, REGISTER_KEYS, 4)) return ST_BAD_ARG;
    const char *pid = lex_get(&args, "id");
    const char *sector = lex_get(&args, "sector");
    if (!dom_valid_token(pid, 12) || !dom_valid_sector(sector)) return ST_BAD_ARG;
    int64_t priority;
    int64_t cost;
    status = lex_decode_int(lex_get(&args, "priority"), 1, 5, &priority);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_get(&args, "cost"), 1, 100000, &cost);
    if (status != ST_OK) return status;
    char line[160];
    status = ops_register(scenario, pid, sector, priority, cost, line, sizeof(line));
    if (status == ST_OK) printf("%s\n", line);
    return status;
}

static StatusCode handle_act(Scenario *scenario, char tokens[][LEX_TOKEN_CAP], int count) {
    ArgList args;
    StatusCode status = lex_parse_args(tokens, count, ACT_KEYS, 2, &args);
    if (status != ST_OK) return status;
    if (!lex_required(&args, ACT_KEYS, 2)) return ST_BAD_ARG;
    const char *pid = lex_get(&args, "id");
    if (!dom_valid_token(pid, 12)) return ST_BAD_ARG;
    int64_t amount;
    status = lex_decode_int(lex_get(&args, "amount"), 1, 1000000, &amount);
    if (status != ST_OK) return status;
    char line[192];
    status = ops_act(scenario, pid, amount, line, sizeof(line));
    if (status == ST_OK) printf("%s\n", line);
    return status;
}

static StatusCode handle_undo(Scenario *scenario, char tokens[][LEX_TOKEN_CAP], int count) {
    ArgList args;
    StatusCode status = lex_parse_args(tokens, count, UNDO_KEYS, 1, &args);
    if (status != ST_OK) return status;
    int64_t steps = 1;
    if (lex_has(&args, "steps")) {
        status = lex_decode_int(lex_get(&args, "steps"), 1, 1000, &steps);
        if (status != ST_OK) return status;
    }
    char line[128];
    status = ops_undo(scenario, steps, line, sizeof(line));
    if (status == ST_OK) printf("%s\n", line);
    return status;
}

static StatusCode handle_eval(Scenario *scenario, char tokens[][LEX_TOKEN_CAP], int count) {
    ArgList args;
    StatusCode status = lex_parse_args(tokens, count, EVAL_KEYS, 1, &args);
    if (status != ST_OK) return status;
    if (!scenario->initialized) return ST_STATE;
    size_t total;
    Plan **all = reg_ordered(&scenario->registry, &total);
    Plan **single = NULL;
    Plan **selected = all;
    size_t selected_count = total;
    if (lex_has(&args, "id")) {
        const char *pid = lex_get(&args, "id");
        if (!dom_valid_token(pid, 12)) {
            free(all);
            return ST_BAD_ARG;
        }
        Plan *plan = reg_get(&scenario->registry, pid);
        if (plan == NULL) {
            free(all);
            return ST_NOT_FOUND;
        }
        single = (Plan **)malloc(sizeof(Plan *));
        if (single == NULL) {
            free(all);
            return ST_STATE;
        }
        single[0] = plan;
        selected = single;
        selected_count = 1;
    }
    int64_t mean;
    int64_t median;
    int64_t p90;
    met_rollup(selected, selected_count, &mean, &median, &p90);
    size_t done = 0;
    size_t index;
    for (index = 0; index < selected_count; index++) {
        if (strcmp(dom_plan_status(selected[index]), "complete") == 0) {
            done++;
        }
    }
    int victory = reg_completed_count(&scenario->registry) >= (size_t)scenario->target;
    printf("EVAL count=%zu done=%zu target=%" PRId64 " victory=%d"
           " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 "\n",
           selected_count, done, scenario->target, victory, mean, median, p90);
    srch_sort(selected, selected_count, "score");
    for (index = 0; index < selected_count; index++) {
        char line[192];
        met_render_score(selected[index], line, sizeof(line));
        printf("%s\n", line);
    }
    free(single);
    free(all);
    return ST_OK;
}

static StatusCode handle_query(Scenario *scenario, char tokens[][LEX_TOKEN_CAP], int count) {
    ArgList args;
    StatusCode status = lex_parse_args(tokens, count, QUERY_KEYS, 4, &args);
    if (status != ST_OK) return status;
    if (!scenario->initialized) return ST_STATE;
    const char *sector = lex_has(&args, "sector") ? lex_get(&args, "sector") : NULL;
    if (sector != NULL && !dom_valid_sector(sector)) return ST_BAD_ARG;
    int64_t minimum = 0;
    if (lex_has(&args, "min_score")) {
        status = lex_decode_int(lex_get(&args, "min_score"), 0, 10000, &minimum);
        if (status != ST_OK) return status;
    }
    const char *mode = lex_has(&args, "sort") ? lex_get(&args, "sort") : "score";
    if (strcmp(mode, "score") != 0 && strcmp(mode, "progress") != 0 &&
        strcmp(mode, "id") != 0) {
        return ST_BAD_ARG;
    }
    int64_t limit = 100;
    if (lex_has(&args, "top")) {
        status = lex_decode_int(lex_get(&args, "top"), 1, 100, &limit);
        if (status != ST_OK) return status;
    }
    size_t total;
    Plan **all = reg_ordered(&scenario->registry, &total);
    Plan **matched = NULL;
    if (total > 0) {
        matched = (Plan **)malloc(total * sizeof(Plan *));
        if (matched == NULL) {
            free(all);
            return ST_STATE;
        }
    }
    size_t match_count = srch_filter(all, total, sector, minimum, matched);
    srch_sort(matched, match_count, mode);
    size_t shown = match_count < (size_t)limit ? match_count : (size_t)limit;
    printf("QUERY matched=%zu shown=%zu sort=%s top=%" PRId64 "\n",
           match_count, shown, mode, limit);
    size_t index;
    for (index = 0; index < shown; index++) {
        Plan *plan = matched[index];
        printf("RESULT rank=%zu id=%s score=%" PRId64 " progress=%" PRId64
               " status=%s\n", index + 1, plan->pid, dom_score_plan(plan),
               plan->progress, dom_plan_status(plan));
    }
    free(matched);
    free(all);
    return ST_OK;
}

static StatusCode handle_state(Scenario *scenario, char tokens[][LEX_TOKEN_CAP], int count) {
    ArgList args;
    StatusCode status = lex_parse_args(tokens, count, NULL, 0, &args);
    if (status != ST_OK) return status;
    if (args.count != 0) return ST_BAD_ARG;
    if (!scenario->initialized) return ST_STATE;
    size_t total;
    printf("STATE name=%s turn=%" PRId64 " budget=%" PRId64 " target=%" PRId64
           " plans=%zu done=%zu\n", scenario->name, scenario->turn, scenario->budget,
           scenario->target, reg_count(&scenario->registry),
           reg_completed_count(&scenario->registry));
    Plan **ordered = reg_ordered(&scenario->registry, &total);
    size_t index;
    for (index = 0; index < total; index++) {
        char line[192];
        met_render_state(ordered[index], line, sizeof(line));
        printf("%s\n", line);
    }
    free(ordered);
    return ST_OK;
}

static StatusCode dispatch(Scenario *scenario, const char *command,
                           char tokens[][LEX_TOKEN_CAP], int count) {
    if (strcmp(command, "INIT") == 0) return handle_init(scenario, tokens, count);
    if (strcmp(command, "REGISTER") == 0) return handle_register(scenario, tokens, count);
    if (strcmp(command, "ACT") == 0) return handle_act(scenario, tokens, count);
    if (strcmp(command, "UNDO") == 0) return handle_undo(scenario, tokens, count);
    if (strcmp(command, "EVAL") == 0) return handle_eval(scenario, tokens, count);
    if (strcmp(command, "QUERY") == 0) return handle_query(scenario, tokens, count);
    if (strcmp(command, "STATE") == 0) return handle_state(scenario, tokens, count);
    return ST_UNKNOWN;
}

int main(void) {
    Scenario scenario;
    ops_init_engine(&scenario);
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char command[16];
        char tokens[LEX_MAX_ARGS][LEX_TOKEN_CAP];
        int count = 0;
        StatusCode status = lex_parse_line(raw, command, sizeof(command), tokens, &count);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (count != 0) {
                printf("ERR %s\n", lex_status_code(ST_BAD_ARG));
                continue;
            }
            break;
        }
        status = dispatch(&scenario, command, tokens, count);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
        }
    }
    ops_free_engine(&scenario);
    return 0;
}
