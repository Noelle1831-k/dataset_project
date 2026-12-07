#include "common.h"

static App app;

static StatusCode dispatch(const LexLine *line, char *out, size_t cap) {
    if (strcmp(line->cmd, "REPORT") == 0) {
        if (lex_no_fields(line) != ST_OK) {
            snprintf(out, cap, "ERR BAD_ARG");
            return ST_BAD_ARG;
        }
        return met_report(&app.core, out, cap);
    }
    if (strcmp(line->cmd, "INIT") == 0) {
        return ops_initialize(&app, line, out, cap);
    }
    if (strcmp(line->cmd, "BOOK") == 0) {
        return ops_book(&app, line, out, cap);
    }
    if (strcmp(line->cmd, "MODIFY") == 0) {
        return ops_modify(&app, line, out, cap);
    }
    if (strcmp(line->cmd, "CANCEL") == 0) {
        return ops_cancel(&app, line, out, cap);
    }
    if (strcmp(line->cmd, "STEP") == 0) {
        return ops_step(&app, line, out, cap);
    }
    if (strcmp(line->cmd, "ROLLBACK") == 0) {
        return ops_rollback(&app, line, out, cap);
    }
    snprintf(out, cap, "ERR BAD_ARG");
    return ST_BAD_ARG;
}

int main(void) {
    char raw[512];
    char out[512];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        int parsed = lex_parse(raw, &line);
        if (parsed == 0) {
            continue;
        }
        if (parsed < 0) {
            puts("ERR BAD_ARG");
            continue;
        }
        if (strcmp(line.cmd, "EXIT") == 0 || strcmp(line.cmd, "QUIT") == 0) {
            break;
        }
        dispatch(&line, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
