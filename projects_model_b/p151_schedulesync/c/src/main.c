#include "common.h"

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
        int count = 0;
        if (!lex_split(line, tokens, LEX_MAX_TOKENS, &count)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 ||
            strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        Pairs pairs;
        if (!lex_parse_pairs(tokens + 1, count - 1, &pairs)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        ops_handle(&engine, tokens[0], &pairs);
    }
    jrn_free(&engine.journal);
    return 0;
}
