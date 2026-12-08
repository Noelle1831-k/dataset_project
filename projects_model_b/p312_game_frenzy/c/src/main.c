#include "common.h"

void rpt_build(Registry *registry, const ArgList *args, Result *result) {
    static const char *const allowed[] = {"id", "mode", "role", "status",
        "min_score", "min_hp", "max_hp", "sort", "top"};
    static const char *const mode_only[] = {"mode"};
    static const char *const leader_keys[] = {"mode", "top"};
    const char *error = NULL;
    if (!lex_check_keys(args, NULL, 0, allowed, 9, &error)) {
        res_error(result, error);
        return;
    }
    if (lex_has(args, "id")) {
        if (args->count != 1) {
            res_error(result, "BAD_ARG");
            return;
        }
        const Player *player = reg_find_const(registry, lex_get(args, "id"));
        if (player == NULL) {
            res_error(result, "NO_PLAYER");
            return;
        }
        char line[MAX_TEXT];
        met_render_player(player, line, sizeof(line));
        res_ok(result, line);
        return;
    }
    char mode[16];
    if (lex_has(args, "mode")) {
        lex_lower_copy(lex_get(args, "mode"), mode, sizeof(mode));
    } else {
        snprintf(mode, sizeof(mode), "%s", "summary");
    }
    Player entries[MAX_PLAYERS];
    int entry_count = reg_count(registry);
    for (int index = 0; index < entry_count; ++index) {
        entries[index] = registry->players[index];
    }
    if (strcmp(mode, "summary") == 0) {
        if (!lex_only_keys(args, mode_only, 1)) {
            res_error(result, "BAD_ARG");
            return;
        }
        MetricSet metrics = met_evaluate(entries, entry_count);
        Player top[1];
        int top_count = srch_leaderboard(registry, 1, top);
        char line[MAX_TEXT];
        snprintf(line, sizeof(line),
                 "REPORT mode=summary tick=%" PRId64 " players=%d alive=%d"
                 " kos=%" PRId64 " mean_score=%" PRId64
                 " median_score=%" PRId64 " top=%s",
                 reg_tick(registry), reg_count(registry),
                 reg_alive_count(registry), reg_total_kos(registry),
                 metrics.mean_score, metrics.median_score,
                 top_count > 0 ? top[0].pid : "-");
        res_ok(result, line);
        return;
    }
    if (strcmp(mode, "stats") == 0) {
        if (!lex_only_keys(args, mode_only, 1)) {
            res_error(result, "BAD_ARG");
            return;
        }
        MetricSet metrics = met_evaluate(entries, entry_count);
        char line[MAX_TEXT];
        snprintf(line, sizeof(line),
                 "REPORT mode=stats players=%d mean_score=%" PRId64
                 " median_score=%" PRId64 " p90_score=%" PRId64
                 " top_score=%" PRId64, reg_count(registry),
                 metrics.mean_score, metrics.median_score, metrics.p90_score,
                 metrics.top_score);
        res_ok(result, line);
        return;
    }
    if (strcmp(mode, "leaderboard") == 0) {
        if (!lex_only_keys(args, leader_keys, 2)) {
            res_error(result, "BAD_ARG");
            return;
        }
        int64_t limit = 3;
        if (lex_has(args, "top")
            && !lex_parse_i64(lex_get(args, "top"), 1, 20, &limit, &error)) {
            res_error(result, error);
            return;
        }
        Player rows[MAX_PLAYERS];
        int shown = srch_leaderboard(registry, limit, rows);
        char line[MAX_TEXT];
        snprintf(line, sizeof(line),
                 "REPORT mode=leaderboard count=%d shown=%d",
                 reg_count(registry), shown);
        res_ok(result, line);
        for (int index = 0; index < shown; ++index) {
            met_render_rank(index + 1, &rows[index], line, sizeof(line));
            res_line(result, line);
        }
        return;
    }
    if (strcmp(mode, "filter") == 0) {
        FilterSpec spec;
        memset(&spec, 0, sizeof(spec));
        if (lex_has(args, "role")) {
            char role[12];
            lex_upper_copy(lex_get(args, "role"), role, sizeof(role));
            if (!dom_role_exists(role)) {
                res_error(result, "UNKNOWN_ROLE");
                return;
            }
            spec.has_role = true;
            spec.role = role;
        }
        char status[12];
        snprintf(status, sizeof(status), "%s", "any");
        if (lex_has(args, "status")) {
            lex_lower_copy(lex_get(args, "status"), status, sizeof(status));
        }
        if (strcmp(status, "any") != 0 && strcmp(status, "alive") != 0
            && strcmp(status, "ko") != 0) {
            res_error(result, "BAD_FILTER");
            return;
        }
        spec.status = status;
        char sort_mode[16];
        snprintf(sort_mode, sizeof(sort_mode), "%s", "score");
        if (lex_has(args, "sort")) {
            lex_lower_copy(lex_get(args, "sort"), sort_mode,
                           sizeof(sort_mode));
        }
        if (strcmp(sort_mode, "score") != 0 && strcmp(sort_mode, "kos") != 0
            && strcmp(sort_mode, "hp") != 0 && strcmp(sort_mode, "id") != 0) {
            res_error(result, "BAD_SORT");
            return;
        }
        if (lex_has(args, "min_score")) {
            if (!lex_parse_i64(lex_get(args, "min_score"), 0, 1000000,
                               &spec.min_score, &error)) {
                res_error(result, error);
                return;
            }
            spec.has_min_score = true;
        }
        if (lex_has(args, "min_hp")) {
            if (!lex_parse_i64(lex_get(args, "min_hp"), 0, 1000,
                               &spec.min_hp, &error)) {
                res_error(result, error);
                return;
            }
            spec.has_min_hp = true;
        }
        if (lex_has(args, "max_hp")) {
            if (!lex_parse_i64(lex_get(args, "max_hp"), 0, 1000,
                               &spec.max_hp, &error)) {
                res_error(result, error);
                return;
            }
            spec.has_max_hp = true;
        }
        if (spec.has_min_hp && spec.has_max_hp
            && spec.min_hp > spec.max_hp) {
            res_error(result, "BAD_FILTER");
            return;
        }
        Player matching[MAX_PLAYERS];
        int matching_count = srch_filter(registry, &spec, matching);
        Player selected[MAX_PLAYERS];
        int shown = 0;
        if (lex_has(args, "top")) {
            int64_t limit = 0;
            if (!lex_parse_i64(lex_get(args, "top"), 1, 20, &limit,
                               &error)) {
                res_error(result, error);
                return;
            }
            shown = srch_top(matching, matching_count, sort_mode, limit,
                             selected);
        } else {
            shown = srch_top(matching, matching_count, sort_mode, -1,
                             selected);
        }
        char line[MAX_TEXT];
        snprintf(line, sizeof(line), "REPORT mode=filter count=%d shown=%d",
                 matching_count, shown);
        res_ok(result, line);
        for (int index = 0; index < shown; ++index) {
            met_render_row(index + 1, &selected[index], line, sizeof(line));
            res_line(result, line);
        }
        return;
    }
    res_error(result, "BAD_MODE");
}

void cli_route(Registry *registry, Journal *journal, const char *command,
               const ArgList *args, Result *result) {
    if (strcmp(command, "INIT") == 0) {
        ops_init(registry, journal, args, result);
    } else if (strcmp(command, "REGISTER") == 0) {
        ops_register(registry, journal, args, result);
    } else if (strcmp(command, "EQUIP") == 0) {
        ops_equip(registry, journal, args, result);
    } else if (strcmp(command, "STRIKE") == 0) {
        ops_strike(registry, journal, args, result);
    } else if (strcmp(command, "STEP") == 0) {
        ops_step(registry, journal, args, result);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(registry, journal, args, result);
    } else if (strcmp(command, "REPORT") == 0) {
        rpt_build(registry, args, result);
    } else {
        res_error(result, "UNKNOWN_COMMAND");
    }
}

int cli_run(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char source[MAX_LINE];
    while (fgets(source, sizeof(source), stdin) != NULL) {
        size_t length = strlen(source);
        while (length > 0 && (source[length - 1] == '\n'
               || source[length - 1] == '\r')) {
            source[length - 1] = '\0';
            --length;
        }
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int token_count = lex_tokenize(source, tokens, MAX_TOKENS);
        if (token_count < 0) {
            printf("ERR BAD_SYNTAX\n");
            continue;
        }
        if (token_count == 0) {
            continue;
        }
        char command[MAX_TOKEN];
        if (!lex_normalize_command(tokens[0], command)) {
            printf("ERR BAD_SYNTAX\n");
            continue;
        }
        ArgList args;
        const char *error = NULL;
        if (!lex_parse_kv(tokens + 1, token_count - 1, &args, &error)) {
            printf("ERR %s\n", error);
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (args.count != 0) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            printf("BYE\n");
            break;
        }
        Result result;
        cli_route(&registry, &journal, command, &args, &result);
        if (result.status != ST_OK) {
            printf("ERR %s\n", result.error);
            continue;
        }
        for (int index = 0; index < result.count; ++index) {
            printf("%s\n", result.lines[index]);
        }
    }
    jrn_free(&journal);
    return 0;
}

int main(void) {
    return cli_run();
}
