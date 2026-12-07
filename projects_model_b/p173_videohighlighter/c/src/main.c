#include "common.h"

int main(void) {
    EngineCtx engine;
    ops_init(&engine);
    char line[SEGMENT_LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        ops_dispatch(&engine, tokens, count);
    }
    ops_free(&engine);
    return 0;
}
