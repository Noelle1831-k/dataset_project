#include "common.h"

static void upper_copy(char *target, const char *source, size_t capacity) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index++;
    }
    target[index] = '\0';
}

int main(void) {
    static Engine engine;
    char raw[512];
    char line[256];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        if (lex_trim(raw, line, sizeof(line)) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        TokenList tokens;
        if (lex_tokenize(line, &tokens) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        char command[TOKEN_LEN];
        upper_copy(command, tokens.items[0], sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            break;
        }
        FieldMap fields;
        if (lex_decode(&tokens, &fields) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        Response response;
        response.count = 0;
        if (strcmp(command, "REGISTER") == 0) {
            ops_register(&engine, &fields, &response);
        } else if (strcmp(command, "RUN") == 0) {
            ops_run(&engine, &fields, &response);
        } else if (strcmp(command, "TUNE") == 0) {
            ops_tune(&engine, &fields, &response);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&engine, &fields, &response);
        } else if (strcmp(command, "FILTER") == 0) {
            ops_filter(&engine, &fields, &response);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            ops_leaderboard(&engine, &fields, &response);
        } else {
            resp_add(&response, "ERR UNKNOWN_CMD");
        }
        for (int index = 0; index < response.count; index++) {
            printf("%s\n", response.lines[index]);
        }
    }
    return 0;
}
