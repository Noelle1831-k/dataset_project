#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = lex_tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        char command[MAX_TOKEN];
        lex_upper(command, tokens[0], sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "REGISTER") == 0) {
            ops_register(&engine, count, tokens, stdout);
        } else if (strcmp(command, "AUDIT") == 0) {
            ops_audit(&engine, count, tokens, stdout);
        } else if (strcmp(command, "REMOVE") == 0) {
            ops_remove(&engine, count, tokens, stdout);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&engine, count, tokens, stdout);
        } else if (strcmp(command, "FILTER") == 0) {
            srch_filter(&registry, count, tokens, stdout);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            srch_leaderboard(&registry, count, tokens, stdout);
        } else if (strcmp(command, "REPORT") == 0) {
            met_report(&registry, count, tokens, stdout);
        } else {
            fprintf(stdout, "ERR UNKNOWN_COMMAND\n");
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
