#include "common.h"

void cli_dispatch(OperationEngine *engine, const char *command,
                   char tokens[][MAX_TOKEN], int count) {
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(engine, tokens, count);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(engine, tokens, count);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(engine, tokens, count);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(engine, tokens, count);
    } else if (strcmp(command, "FILTER") == 0) {
        srch_filter(&engine->registry, tokens, count);
    } else if (strcmp(command, "PLAN") == 0) {
        srch_plan(&engine->registry, tokens, count);
    } else if (strcmp(command, "REPORT") == 0) {
        if (count == 0) met_report(&engine->registry);
        else printf("ERR SYNTAX\n");
    } else {
        printf("ERR COMMAND\n");
    }
}

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count <= 0) continue;
        char command[MAX_TOKEN];
        size_t length = strlen(tokens[0]);
        if (length >= sizeof(command)) continue;
        memcpy(command, tokens[0], length + 1);
        for (size_t i = 0; i < length; ++i) {
            command[i] = (char)toupper((unsigned char)command[i]);
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        cli_dispatch(&engine, command, tokens + 1, count - 1);
    }
    ops_free(&engine);
    return 0;
}
