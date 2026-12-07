#include "common.h"

int main(void) {
    Engine engine;
    reg_init(&engine.registry);
    StatusCode status = jrn_init(&engine.journal);
    if (status != ST_OK) {
        printf("ERR %s\n", st_code(status));
        return 0;
    }
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int ntok = 0;
        status = lex_split(line, tokens, MAX_TOKENS, &ntok);
        if (status != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (ntok != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        status = ops_dispatch(&engine, tokens, ntok);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
