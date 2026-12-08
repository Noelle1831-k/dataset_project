#include "common.h"

static void main_copy_args(const LexLine *line, LexLine *args) {
    args->count = line->count - 1;
    for (int index = 1; index < line->count; index++) {
        snprintf(args->tok[index - 1], LEX_TOKEN_CAP, "%s", line->tok[index]);
    }
}

int main(void) {
    Registry reg;
    Journal journal;
    OperationEngine engine;
    reg_init(&reg);
    jrn_init(&journal);
    ops_init(&engine, &reg, &journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexLine tokens;
        if (!lex_split(line, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) continue;
        lex_upper(tokens.tok[0]);
        if (strcmp(tokens.tok[0], "EXIT") == 0 || strcmp(tokens.tok[0], "QUIT") == 0) break;
        LexLine args;
        main_copy_args(&tokens, &args);
        ops_handle(&engine, tokens.tok[0], &args);
    }
    jrn_free(&journal);
    reg_free(&reg);
    return 0;
}
