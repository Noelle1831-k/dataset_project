#include "common.h"

static OperationEngine engine;

static void dispatch(const TokenLine *line) {
    const char *command = line->tokens[0];
    if (strcmp(command, "DEFINE") == 0) {
        ops_define(&engine, line);
    } else if (strcmp(command, "LOAD") == 0) {
        ops_load(&engine, line);
    } else if (strcmp(command, "APPLY") == 0) {
        ops_apply(&engine, line);
    } else if (strcmp(command, "ADJUST") == 0) {
        ops_adjust(&engine, line);
    } else if (strcmp(command, "INSPECT") == 0) {
        ops_inspect(&engine, line);
    } else if (strcmp(command, "SEARCH") == 0) {
        ops_search(&engine, line);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(&engine, line);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    char raw[1024];
    char cleaned[1024];
    ops_init(&engine);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        if (!lex_clean_line(raw, cleaned, sizeof(cleaned))) {
            continue;
        }
        TokenLine line;
        lex_split(cleaned, &line);
        if (line.count == 0) {
            continue;
        }
        if (strcmp(line.tokens[0], "EXIT") == 0
            || strcmp(line.tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&line);
    }
    return 0;
}
