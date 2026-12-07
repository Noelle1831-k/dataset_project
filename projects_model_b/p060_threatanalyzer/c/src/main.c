#include "common.h"

static void report_error(StatusCode status) { printf("ERR %s\n", st_name(status)); }

int main(void) {
    char line[2048];
    char *tokens[TOK_MAX];
    char *keys[FIELD_MAX];
    char *values[FIELD_MAX];
    Engine engine;
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_tokenize(line, tokens, TOK_MAX);
        if (count < 0) { report_error(ST_SYNTAX); continue; }
        if (count == 0) continue;
        int fields = 0;
        StatusCode status = ST_OK;
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) report_error(ST_BAD_ARG);
            else break;
            continue;
        } else if (strcmp(tokens[0], "REGISTER") == 0 || strcmp(tokens[0], "UPDATE") == 0 ||
                   strcmp(tokens[0], "REMOVE") == 0 || strcmp(tokens[0], "ROLLBACK") == 0) {
            status = lex_fields(tokens + 1, count - 1, keys, values, &fields);
            if (status == ST_OK && strcmp(tokens[0], "REGISTER") == 0) status = ops_register(&engine, keys, values, fields);
            else if (status == ST_OK && strcmp(tokens[0], "UPDATE") == 0) status = ops_update(&engine, keys, values, fields);
            else if (status == ST_OK && strcmp(tokens[0], "REMOVE") == 0) status = ops_remove(&engine, keys, values, fields);
            else if (status == ST_OK) status = ops_rollback(&engine, keys, values, fields);
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            status = srch_filter(&engine.reg, tokens + 1, count - 1);
        } else if (strcmp(tokens[0], "LEADERBOARD") == 0) {
            status = lex_fields(tokens + 1, count - 1, keys, values, &fields);
            if (status == ST_OK) status = srch_leaderboard(&engine.reg, keys, values, fields);
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            if (count != 1) status = ST_BAD_ARG;
            else met_print_report(&engine.reg, &engine.jrn);
        } else status = ST_SYNTAX;
        if (status != ST_OK) report_error(status);
    }
    return 0;
}
