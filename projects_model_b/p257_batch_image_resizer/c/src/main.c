#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal, 512);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        char out[MAX_OUTPUT];
        ops_execute(&registry, &journal, tokens, count, out, sizeof(out));
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    jrn_free(&journal);
    return 0;
}
