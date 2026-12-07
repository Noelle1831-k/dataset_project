#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[MAX_LINE];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        const int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) continue;
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        const char *error = NULL;
        if (strcmp(tokens[0], "REGISTER") == 0) {
            error = ops_register(&registry, &journal, tokens, count);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            error = ops_update(&registry, &journal, tokens, count);
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            error = ops_remove(&registry, &journal, tokens, count);
        } else if (strcmp(tokens[0], "SCAN") == 0) {
            error = ops_scan(&registry, &journal, tokens, count);
        } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
            error = ops_rollback(&registry, &journal, tokens, count);
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            error = srch_handle(&registry, tokens + 1, count - 1);
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            error = met_handle(&registry, tokens + 1, count - 1);
        } else {
            error = "UNKNOWN_COMMAND";
        }
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
