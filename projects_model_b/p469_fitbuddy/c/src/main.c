#include "common.h"

static bool is_exit_command(const char *command) {
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

StatusCode cmd_execute(OperationEngine *engine, char **tokens, int count,
                       Response *response) {
    char command[16];
    lex_upper(tokens[0], command, sizeof(command));
    if (strcmp(command, "REGISTER") == 0) {
        if (!lex_require_argc(count, 5)) {
            return ST_SYNTAX;
        }
        return ops_register(engine, tokens[1], tokens[2], tokens[3], tokens[4], response);
    }
    if (strcmp(command, "LOG") == 0) {
        if (!lex_require_argc(count, 5)) {
            return ST_SYNTAX;
        }
        return ops_log(engine, tokens[1], tokens[2], tokens[3], tokens[4], response);
    }
    if (strcmp(command, "PLAN") == 0) {
        if (!lex_require_argc(count, 2)) {
            return ST_SYNTAX;
        }
        return ops_plan(engine, tokens[1], response);
    }
    if (strcmp(command, "FILTER") == 0) {
        if (!lex_require_argc(count, 4)) {
            return ST_SYNTAX;
        }
        return srch_filter(tokens[1], tokens[2], tokens[3], response);
    }
    if (strcmp(command, "REPORT") == 0) {
        if (!lex_require_argc(count, 2)) {
            return ST_SYNTAX;
        }
        return met_report(&engine->registry, tokens[1], response);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (!lex_require_argc(count, 2)) {
            return ST_SYNTAX;
        }
        return srch_leaderboard(&engine->registry, tokens[1], response);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (!lex_require_argc(count, 2)) {
            return ST_SYNTAX;
        }
        int64_t requested = 0;
        StatusCode status = lex_int(tokens[1], &requested);
        if (status != ST_OK) {
            return status;
        }
        if (requested < 1 || requested > 50) {
            return ST_DOMAIN;
        }
        int64_t applied = 0;
        status = jrn_rollback(&engine->journal, &engine->registry, requested, &applied);
        if (status != ST_OK) {
            return status;
        }
        char line[MAX_LINE_BYTES];
        snprintf(line, sizeof(line), "OK ROLLBACK %" PRId64, applied);
        resp_add(response, line);
        return ST_OK;
    }
    return ST_SYNTAX;
}

int main(void) {
    static OperationEngine engine;
    ops_init(&engine);
    char line[MAX_INPUT_BYTES];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[16];
        lex_upper(tokens[0], command, sizeof(command));
        if (is_exit_command(command)) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        Response response;
        resp_init(&response);
        StatusCode status = cmd_execute(&engine, tokens, count, &response);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        for (int index = 0; index < response.count; index++) {
            printf("%s\n", response.rows[index]);
        }
    }
    return 0;
}
