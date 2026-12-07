#include "common.h"

static int is_blank(const char *line) {
    while (*line != '\0') {
        if (!isspace((unsigned char)*line)) return 0;
        ++line;
    }
    return 1;
}

static void print_lines(const Lines *lines) {
    int i;
    for (i = 0; i < lines->count; ++i) printf("%s\n", lines->items[i]);
}

int main(void) {
    Engine engine;
    char line[8192];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        Lines out;
        Err err;
        StatusCode status;
        int stop = 0;
        if (is_blank(line)) continue;
        err.code[0] = '\0';
        lines_init(&out);
        if (!lex_parse(line, &tokens, &err)) {
            printf("ERR %s\n", err.code);
            continue;
        }
        if (strcmp(tokens.cmd, "EXIT") == 0 || strcmp(tokens.cmd, "QUIT") == 0) {
            if (tokens.count != 0) { err_set(&err, "SYNTAX"); status = ST_BAD_ARG; }
            else { status = ST_OK; stop = 1; }
        } else if (strcmp(tokens.cmd, "REGISTER") == 0) {
            status = (StatusCode)ops_register(&engine, &tokens, &out, &err);
        } else if (strcmp(tokens.cmd, "UPDATE") == 0) {
            status = (StatusCode)ops_update(&engine, &tokens, &out, &err);
        } else if (strcmp(tokens.cmd, "REMOVE") == 0) {
            status = (StatusCode)ops_remove(&engine, &tokens, &out, &err);
        } else if (strcmp(tokens.cmd, "ROLLBACK") == 0) {
            status = (StatusCode)ops_rollback(&engine, &tokens, &out, &err);
        } else if (strcmp(tokens.cmd, "FILTER") == 0) {
            status = (StatusCode)srch_filter(&engine.reg, &tokens, &out, &err);
        } else if (strcmp(tokens.cmd, "LEADERBOARD") == 0) {
            status = (StatusCode)srch_leaderboard(&engine.reg, &tokens, &out, &err);
        } else if (strcmp(tokens.cmd, "REPORT") == 0) {
            if (tokens.count != 0) { err_set(&err, "SYNTAX"); status = ST_BAD_ARG; }
            else status = (StatusCode)met_report(&engine.reg, jrn_depth(&engine.jrn), &out, &err);
        } else {
            err_set(&err, "CMD");
            status = ST_BAD_ARG;
        }
        if (status != ST_OK) printf("ERR %s\n", err.code[0] == '\0' ? "INTERNAL" : err.code);
        else print_lines(&out);
        lines_free(&out);
        if (stop) break;
    }
    return 0;
}
