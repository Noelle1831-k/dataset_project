#include "common.h"

static bool stopping(const char *name) {
    return strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0 ||
           strcmp(name, "EOF") == 0;
}

static bool blank_line(const char *line) {
    size_t index;
    for (index = 0; line[index] != '\0'; index++) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

static void trim_eol(char *line) {
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[len - 1] = '\0';
        len--;
    }
}

static void report_status(StatusCode st) {
    printf("ERR %s\n", st_code(st));
}

static StatusCode dispatch(Engine *engine, const char *name, const Fields *fields,
                           Lines *out) {
    if (strcmp(name, "ROUTE") == 0) {
        return ops_create(engine, fields, out);
    }
    if (strcmp(name, "UPDATE") == 0) {
        return ops_update(engine, fields, out);
    }
    if (strcmp(name, "REMOVE") == 0) {
        return ops_remove(engine, fields, out);
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        return ops_rollback(engine, fields, out);
    }
    if (strcmp(name, "PLAN") == 0) {
        return srch_plan(engine, fields, out);
    }
    if (strcmp(name, "FILTER") == 0) {
        return srch_filter(engine, fields, out);
    }
    if (strcmp(name, "LEADERBOARD") == 0) {
        return srch_leaderboard(engine, fields, out);
    }
    if (strcmp(name, "REPORT") == 0) {
        return met_report(engine, fields, out);
    }
    return ST_SYNTAX;
}

int main(void) {
    Engine engine;
    char raw[2048];
    reg_init(&engine.reg);
    jrn_init(&engine.journal);
    while (fgets(raw, sizeof raw, stdin) != NULL) {
        Tokens tokens;
        Fields fields;
        Lines out;
        StatusCode st;
        int row;
        trim_eol(raw);
        if (blank_line(raw)) {
            continue;
        }
        st = lex_tokenize(raw, &tokens);
        if (st != ST_OK) {
            report_status(st);
            continue;
        }
        if (stopping(tokens.text[0])) {
            break;
        }
        st = lex_decode_kv(&tokens, &fields);
        if (st != ST_OK) {
            report_status(st);
            continue;
        }
        lines_init(&out);
        st = dispatch(&engine, tokens.text[0], &fields, &out);
        if (st != ST_OK) {
            report_status(st);
            lines_free(&out);
            continue;
        }
        for (row = 0; row < out.count; row++) {
            printf("%s\n", out.rows[row]);
        }
        lines_free(&out);
    }
    reg_free(&engine.reg);
    jrn_free(&engine.journal);
    return 0;
}
