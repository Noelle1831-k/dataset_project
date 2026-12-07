#include "common.h"

static Engine engine;

static const char *status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUP_ID: return "DUP_ID";
        case ST_CMD: return "CMD";
        default: return "ARG";
    }
}

static bool blank_line(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) return false;
    }
    return true;
}

int main(void) {
    char line[8192];
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[--length] = '\0';
        }
        if (blank_line(line)) continue;
        ParsedLine parsed;
        StatusCode status = lex_parse_line(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        status = ops_execute(&engine, &parsed);
        if (status != ST_OK) printf("ERR %s\n", status_name(status));
    }
    return 0;
}
