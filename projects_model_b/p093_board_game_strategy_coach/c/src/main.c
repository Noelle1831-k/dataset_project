#include "common.h"

static void dispatch(OperationEngine *engine, const Tokens *tokens, const char *command) {
    Fields fields;
    if (!lex_parse(tokens, &fields)) {
        printf("ERR BAD_SYNTAX\n");
        return;
    }
    if (strcmp(command, "INIT") == 0) (void)ops_init(engine, &fields);
    else if (strcmp(command, "REGISTER") == 0) (void)ops_register(engine, &fields);
    else if (strcmp(command, "UPDATE") == 0) (void)ops_update(engine, &fields);
    else if (strcmp(command, "REMOVE") == 0) (void)ops_remove(engine, &fields);
    else if (strcmp(command, "EVAL") == 0) (void)ops_evaluate(engine, &fields);
    else if (strcmp(command, "ROLLBACK") == 0) (void)ops_rollback(engine, &fields);
    else if (strcmp(command, "LEADERBOARD") == 0) (void)ops_leaderboard(engine, &fields);
    else printf("ERR UNKNOWN_CMD\n");
}

int main(void) {
    OperationEngine engine;
    char line[4096];
    memset(&engine, 0, sizeof(engine));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (!lex_split(line, &tokens)) {
            printf("ERR BAD_SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) continue;
        char command[TOKEN_LEN];
        strcpy(command, tokens.items[0].text);
        for (int index = 0; command[index] != '\0'; index++) {
            command[index] = (char)toupper((unsigned char)command[index]);
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        dispatch(&engine, &tokens, command);
    }
    return 0;
}
