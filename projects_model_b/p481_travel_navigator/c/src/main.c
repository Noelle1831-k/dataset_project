#include "common.h"

int main(void) {
    Registry registry;
    Ops ops;
    reg_init(&registry);
    ops_init(&ops, &registry);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenVec tokens;
        int token_count = lex_tokenize(line, &tokens);
        if (token_count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (token_count == 0) {
            continue;
        }
        char command[MAX_TOKEN];
        strcpy(command, tokens.items[0]);
        lex_upper(command);
        if (strcmp(command, "EXIT") == 0) {
            if (token_count != 1) {
                printf("ERR ARG\n");
                continue;
            }
            printf("OK EXIT\n");
            ops_free(&ops);
            reg_free(&registry);
            return 0;
        }
        TokenVec payload;
        payload.count = 0;
        for (int index = 1; index < token_count; ++index) {
            strcpy(payload.items[payload.count], tokens.items[index]);
            payload.count += 1;
        }
        PairMap pairs;
        if (!lex_parse_pairs(&payload, &pairs)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        ops_dispatch(&ops, command, &pairs);
    }
    ops_free(&ops);
    reg_free(&registry);
    return 0;
}
