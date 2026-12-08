#include "common.h"

static int show_error(const char *err, int *stop) {
    printf("ERR %s\n", err ? err : "SYNTAX");
    *stop = 0;
    return 0;
}

int main(void) {
    OpEngine engine;
    char raw[2048];
    int stop = 0;
    if (ops_init(&engine) != ST_OK) {
        printf("ERR MEMORY\n");
        return 0;
    }
    while (!stop && fgets(raw, sizeof(raw), stdin) != NULL) {
        Line line;
        OutList out;
        const char *err = NULL;
        char *newline;
        int blank = 1;
        out.count = 0;
        newline = strpbrk(raw, "\r\n");
        if (newline != NULL) *newline = '\0';
        for (int i = 0; raw[i] != '\0'; i++) if (!isspace((unsigned char)raw[i])) blank = 0;
        if (blank) continue;
        if (lex_line(raw, &line, &err) != ST_OK) { show_error(err, &stop); continue; }
        if (strcmp(line.command, "REGISTER") == 0) {
            if (ops_register(&engine, &line, out.rows[0], OUT_WIDTH, &err) == ST_OK) out.count = 1;
            else show_error(err, &stop);
        } else if (strcmp(line.command, "UPDATE") == 0) {
            if (ops_update(&engine, &line, out.rows[0], OUT_WIDTH, &err) == ST_OK) out.count = 1;
            else show_error(err, &stop);
        } else if (strcmp(line.command, "REMOVE") == 0) {
            if (ops_remove(&engine, &line, out.rows[0], OUT_WIDTH, &err) == ST_OK) out.count = 1;
            else show_error(err, &stop);
        } else if (strcmp(line.command, "ROLLBACK") == 0) {
            int steps;
            if (lex_ensure(&line, "steps", "steps", &err) != ST_OK) { show_error(err, &stop); continue; }
            if (lex_int(lex_find(&line, "steps"), 1, 100, &steps, &err) != ST_OK) { show_error(err, &stop); continue; }
            if (ops_rollback(&engine, steps, out.rows[0], OUT_WIDTH, &err) == ST_OK) out.count = 1;
            else show_error(err, &stop);
        } else if (strcmp(line.command, "FILTER") == 0) {
            if (srch_filter(&engine.reg, &line, &out, &err) != ST_OK) show_error(err, &stop);
        } else if (strcmp(line.command, "LEADERBOARD") == 0) {
            if (srch_leaderboard(&engine.reg, &line, &out, &err) != ST_OK) show_error(err, &stop);
        } else if (strcmp(line.command, "REPORT") == 0) {
            if (lex_ensure(&line, "", "", &err) != ST_OK) { show_error(err, &stop); continue; }
            met_report(&engine.reg, out.rows[0], OUT_WIDTH);
            out.count = 1;
        } else if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            if (lex_ensure(&line, "", "", &err) != ST_OK) show_error(err, &stop);
            else stop = 1;
        } else {
            show_error("SYNTAX", &stop);
        }
        for (int i = 0; i < out.count; i++) printf("%s\n", out.rows[i]);
    }
    jrn_free(&engine.jrn);
    return 0;
}
