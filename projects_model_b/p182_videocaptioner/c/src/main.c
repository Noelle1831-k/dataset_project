#include "common.h"

static StatusCode dispatch(Registry *reg, Journal *journal, const ParsedLine *line,
                           bool *stop) {
    if (strcmp(line->name, "EXIT") == 0 || strcmp(line->name, "QUIT") == 0) {
        if (line->count > 0) {
            return ST_BAD_ARG;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(line->name, "REGISTER") == 0) {
        return ops_register(reg, journal, line);
    }
    if (strcmp(line->name, "CAPTION") == 0) {
        return ops_caption(reg, journal, line);
    }
    if (strcmp(line->name, "UPDATE") == 0) {
        return ops_update(reg, journal, line);
    }
    if (strcmp(line->name, "REMOVE") == 0) {
        return ops_remove(reg, journal, line);
    }
    if (strcmp(line->name, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, line);
    }
    if (strcmp(line->name, "FILTER") == 0) {
        return ops_filter(reg, line);
    }
    if (strcmp(line->name, "REPORT") == 0) {
        return ops_report(reg, line);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry reg;
    Journal journal;
    ParsedLine parsed;
    char raw[1024];
    reg_init(&reg);
    jrn_init(&journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        bool overflow = false;
        if (strchr(raw, '\n') == NULL && !feof(stdin)) {
            overflow = true;
            int ch = 0;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
                ch = 0;
            }
        }
        StatusCode status = overflow ? ST_SYNTAX : lex_parse_line(raw, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (parsed.name[0] == '\0') {
            continue;
        }
        bool stop = false;
        status = dispatch(&reg, &journal, &parsed, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&reg);
    return 0;
}
