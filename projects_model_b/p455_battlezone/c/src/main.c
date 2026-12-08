#include "common.h"

static bool known_command(const char *command) {
    static const char *const COMMANDS[] = {
        "INIT", "REGISTER", "MOVE", "FIRE", "FILTER", "UNDO", "REPORT"
    };
    for (size_t index = 0; index < sizeof(COMMANDS) / sizeof(COMMANDS[0]); ++index) {
        if (strcmp(command, COMMANDS[index]) == 0) return true;
    }
    return false;
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count == 0) continue;
        char command[32];
        size_t length = strlen(tokens[0]);
        if (length >= sizeof(command)) length = sizeof(command) - 1;
        for (size_t index = 0; index < length; ++index) {
            command[index] = (char)toupper((unsigned char)tokens[0][index]);
        }
        command[length] = '\0';
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (count > 1) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            printf("OK EXIT\n");
            break;
        }
        if (!known_command(command)) {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        ops_execute(&engine, command, tokens, count);
    }
    jrn_free(&engine.journal);
    return 0;
}
