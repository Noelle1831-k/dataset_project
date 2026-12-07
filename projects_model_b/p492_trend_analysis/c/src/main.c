#include "common.h"

int main(void) {
    static Registry registry;
    static Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        const StatusCode lexed = lex_tokenize(line, &tokens);
        if (lexed != ST_OK) {
            printf("%s\n", lex_error(lexed));
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[TOKEN_CAP];
        memcpy(command, tokens.items[0], strlen(tokens.items[0]) + 1);
        lex_upper(command);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        StatusCode status = ST_SYNTAX;
        if (strcmp(command, "TRACK") == 0) {
            status = ops_track(&engine, &tokens, 1);
        } else if (strcmp(command, "UPDATE") == 0) {
            status = ops_update(&engine, &tokens, 1);
        } else if (strcmp(command, "REMOVE") == 0) {
            status = ops_remove(&engine, &tokens, 1);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &tokens, 1);
        } else if (strcmp(command, "FILTER") == 0) {
            status = srch_filter(&registry, &tokens, 1);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&registry, &tokens, 1);
        } else if (strcmp(command, "REPORT") == 0) {
            if (tokens.count != 1) {
                status = ST_BAD_ARG;
            } else {
                status = ST_OK;
                met_report(&registry);
            }
        }
        if (status != ST_OK) {
            printf("%s\n", lex_error(status));
        }
    }
    return 0;
}
