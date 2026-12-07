#include "common.h"

static bool line_is_blank(const char *line) {
    const char *cursor = line;
    while (*cursor != '\0') {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
        cursor++;
    }
    return true;
}

static StatusCode route(Registry *registry, Journal *journal,
                        const Params *params, Output *output, bool *stop) {
    const char *steps_keys[] = {"steps"};
    const char *filter_keys[] = {"min_points", "max_budget"};
    const char *leader_keys[] = {"limit"};
    const char *exit_keys[] = {NULL};
    char team_id[9];
    int64_t number = 0;
    StatusCode status = ST_OK;
    if (strcmp(params->command, "EXIT") == 0 ||
        strcmp(params->command, "QUIT") == 0) {
        status = lex_ensure_keys(params, exit_keys, 0, NULL, 0);
        if (status == ST_OK) {
            *stop = true;
        }
        return status;
    }
    if (strcmp(params->command, "REGISTER") == 0) {
        status = jrn_begin(journal, registry);
        if (status != ST_OK) {
            return status;
        }
        status = ops_register(registry, params, output);
        if (status != ST_OK) {
            jrn_discard(journal);
        }
        return status;
    }
    if (strcmp(params->command, "CONTRACT") == 0) {
        status = jrn_begin(journal, registry);
        if (status != ST_OK) {
            return status;
        }
        status = ops_contract(registry, params, output);
        if (status != ST_OK) {
            jrn_discard(journal);
        }
        return status;
    }
    if (strcmp(params->command, "PLAY") == 0) {
        status = jrn_begin(journal, registry);
        if (status != ST_OK) {
            return status;
        }
        status = ops_play(registry, params, output);
        if (status != ST_OK) {
            jrn_discard(journal);
        }
        return status;
    }
    if (strcmp(params->command, "ROLLBACK") == 0) {
        status = lex_ensure_keys(params, steps_keys, 1, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(params, "steps", 1, MAX_STEPS, &number);
        if (status != ST_OK) {
            return status;
        }
        return jrn_rollback(journal, registry, (int)number, output);
    }
    if (strcmp(params->command, "FILTER") == 0) {
        int64_t min_points = 0;
        int64_t max_budget = 0;
        status = lex_ensure_keys(params, filter_keys, 2, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(params, "min_points", 0, 1000, &min_points);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(params, "max_budget", 0, 5000000, &max_budget);
        if (status != ST_OK) {
            return status;
        }
        return srch_filter(registry, min_points, max_budget, output);
    }
    if (strcmp(params->command, "LEADERBOARD") == 0) {
        status = lex_ensure_keys(params, leader_keys, 1, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(params, "limit", 1, MAX_TEAMS, &number);
        if (status != ST_OK) {
            return status;
        }
        return srch_leaderboard(registry, (int)number, output);
    }
    if (strcmp(params->command, "REPORT") == 0) {
        if (params->argc == 0) {
            return met_league_report(registry, output);
        }
        if (params->argc != 1 || !lex_has(params, "id")) {
            return ST_SYNTAX;
        }
        status = lex_ident(params, "id", 8, team_id);
        if (status != ST_OK) {
            return status;
        }
        return met_team_report(registry, team_id, output);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[1024];
    reg_init(&registry);
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Params params;
        Output output;
        StatusCode status = ST_OK;
        bool stop = false;
        if (line_is_blank(line)) {
            continue;
        }
        met_out_init(&output);
        status = lex_parse(line, &params);
        if (status == ST_OK) {
            status = route(&registry, &journal, &params, &output, &stop);
        }
        if (status == ST_OK) {
            met_out_print(&output);
        } else {
            printf("ERR %s\n", st_code(status));
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
