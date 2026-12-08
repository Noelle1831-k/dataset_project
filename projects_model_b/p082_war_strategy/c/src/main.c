#include "common.h"

static StatusCode handle_report(OperationEngine *engine, const ParsedLine *line) {
    static const char *const allowed[] = {
        "mode", "owner", "terrain", "min_income", "max_income", "min_troops",
        "max_troops", "sort", "dir", "limit", "k"
    };
    static const char *const stats_allowed[] = {"mode"};
    int mode_index;
    StatusCode status = lex_allow_only(line, allowed, 11);
    if (status != ST_OK) {
        return status;
    }
    mode_index = lex_find_arg(line, "mode");
    if (mode_index < 0) {
        return ST_BAD_ARG;
    }
    if (strcmp(line->args[mode_index].value, "filter") == 0) {
        Territory rows[MAX_TERRITORIES];
        int count = 0;
        status = srch_filter(&engine->registry, line, rows, &count);
        if (status == ST_OK) {
            met_print_filter(rows, count);
        }
        return status;
    }
    if (strcmp(line->args[mode_index].value, "leaderboard") == 0) {
        OwnerTotal totals[MAX_TERRITORIES];
        OwnerScore rows[MAX_TERRITORIES];
        int total_count = reg_owner_totals(&engine->registry, totals,
                                           MAX_TERRITORIES);
        int count = 0;
        status = srch_leaderboard(totals, total_count, line, rows, &count);
        if (status == ST_OK) {
            met_print_leaderboard(rows, count);
        }
        return status;
    }
    if (strcmp(line->args[mode_index].value, "stats") == 0) {
        OwnerTotal totals[MAX_TERRITORIES];
        int total_count;
        status = lex_allow_only(line, stats_allowed, 1);
        if (status != ST_OK) {
            return status;
        }
        total_count = reg_owner_totals(&engine->registry, totals,
                                       MAX_TERRITORIES);
        met_print_stats(&engine->registry, total_count);
        return ST_OK;
    }
    return ST_BAD_ARG;
}

static StatusCode dispatch(OperationEngine *engine, const ParsedLine *line) {
    if (strcmp(line->command, "INIT") == 0) {
        return ops_init(engine, line);
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(engine, line);
    }
    if (strcmp(line->command, "MOBILIZE") == 0) {
        return ops_mobilize(engine, line);
    }
    if (strcmp(line->command, "MARCH") == 0) {
        return ops_march(engine, line);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, line);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return handle_report(engine, line);
    }
    if (strcmp(line->command, "INSPECT") == 0) {
        const Territory *territory = NULL;
        StatusCode status = ops_inspect(engine, line, &territory);
        if (status == ST_OK) {
            met_print_inspect(territory);
        }
        return status;
    }
    return ST_UNKNOWN_CMD;
}

int main(void) {
    OperationEngine engine;
    char text[4096];
    ops_engine_init(&engine);
    while (fgets(text, sizeof(text), stdin) != NULL) {
        ParsedLine line;
        StatusCode status = lex_parse_line(text, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (!line.present) {
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0
            || strcmp(line.command, "QUIT") == 0) {
            break;
        }
        status = dispatch(&engine, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
        }
    }
    ops_engine_dispose(&engine);
    return 0;
}
