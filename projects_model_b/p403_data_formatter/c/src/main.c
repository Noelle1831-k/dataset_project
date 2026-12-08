#include "common.h"

typedef StatusCode (*Handler)(Engine *, const Params *);

typedef struct {
    const char *name;
    Handler handler;
} CommandEntry;

static const CommandEntry COMMANDS[] = {
    { "DEFINE", ops_define },
    { "APPEND", ops_append },
    { "FILTER", ops_filter },
    { "FORMAT", ops_format },
    { "ROLLBACK", ops_rollback },
    { "REPORT", ops_report },
    { "LEADERBOARD", ops_leaderboard }
};

static const char *status_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_RANGE:
            return "RANGE";
        case ST_SYNTAX:
            return "SYNTAX";
        default:
            return "SYNTAX";
    }
}

static bool line_is_blank(const char *line) {
    size_t i;
    for (i = 0; line[i] != '\0'; i++) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

int main(void) {
    char line[2048];
    Engine engine;
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status;
        size_t i;
        bool found = false;
        if (line_is_blank(line)) {
            continue;
        }
        status = lex_tokenize(line, &parsed);
        if (status != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.params.count > 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        for (i = 0; i < sizeof(COMMANDS) / sizeof(COMMANDS[0]); i++) {
            if (strcmp(parsed.command, COMMANDS[i].name) == 0) {
                status = COMMANDS[i].handler(&engine, &parsed.params);
                found = true;
                break;
            }
        }
        if (!found) {
            printf("ERR SYNTAX\n");
        } else if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
        }
    }
    ops_free(&engine);
    return 0;
}
