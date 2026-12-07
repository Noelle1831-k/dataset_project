#include "common.h"

static bool main_known_command(const char *command) {
    return strcmp(command, "INIT") == 0 ||
           strcmp(command, "REGISTER") == 0 ||
           strcmp(command, "LOADOUT") == 0 ||
           strcmp(command, "RUN") == 0 ||
           strcmp(command, "ROLLBACK") == 0 ||
           strcmp(command, "LEADERBOARD") == 0 ||
           strcmp(command, "EXIT") == 0;
}

static bool main_blank_line(const char *line) {
    size_t index;
    for (index = 0; line[index] != '\0'; index += 1) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

static void main_emit(const Response *response) {
    int index;
    for (index = 0; index < response->count; index += 1) {
        puts(response->lines[index]);
    }
}

int main(void) {
    char line[1024];
    char tokens[32][DRC_TOKEN_MAX];
    Engine engine;
    ops_init_engine(&engine);
    while (fgets(line, sizeof line, stdin) != NULL) {
        size_t length = strlen(line);
        int token_count;
        const char *command;
        ParseResult parsed;
        Response response;
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
            length -= 1;
        }
        if (length > 0 && line[length - 1] == '\r') {
            line[length - 1] = '\0';
        }
        if (main_blank_line(line)) {
            continue;
        }
        token_count = lex_split(line, tokens, 32);
        if (token_count < 0) {
            puts("ERR SYNTAX");
            continue;
        }
        if (token_count == 0) {
            continue;
        }
        command = tokens[0];
        if (!main_known_command(command)) {
            puts("ERR UNKNOWN_CMD");
            continue;
        }
        if (strcmp(command, "EXIT") == 0) {
            if (token_count != 1) {
                puts("ERR SYNTAX");
                continue;
            }
            break;
        }
        lex_parse_fields((const char (*)[DRC_TOKEN_MAX])&tokens[1],
                         token_count - 1, &parsed);
        if (!parsed.ok) {
            puts("ERR SYNTAX");
            continue;
        }
        if (strcmp(command, "INIT") != 0 && !engine.initialized) {
            puts("ERR NO_INIT");
            continue;
        }
        memset(&response, 0, sizeof response);
        ops_execute(&engine, command, &parsed.fields, &response);
        main_emit(&response);
    }
    return 0;
}
