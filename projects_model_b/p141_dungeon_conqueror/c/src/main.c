#include "common.h"

static Engine engine;

static void strip_newline(char *line) {
    size_t len = strlen(line);
    while (len > 0) {
        char last = line[len - 1];
        if (last != '\n' && last != '\r' && last != ' ') {
            break;
        }
        line[len - 1] = '\0';
        len -= 1;
    }
}

int main(void) {
    ops_init(&engine);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        strip_newline(line);
        Tokens tokens;
        int count = lex_tokenize(line, &tokens);
        if (count == 0) {
            continue;
        }
        char verb[24];
        if (lex_enum(tokens.items[0], verb, sizeof(verb)) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            break;
        }
        Tokens args;
        args.n = count - 1;
        for (int i = 1; i < count; ++i) {
            strncpy(args.items[i - 1], tokens.items[i], LEX_TOKEN_LEN - 1);
            args.items[i - 1][LEX_TOKEN_LEN - 1] = '\0';
        }
        Pair pairs[LEX_MAX_TOKENS];
        int np = 0;
        if (lex_parse_pairs(&args, pairs, &np) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        Outcome out = ops_apply(&engine, verb, pairs, np);
        for (int i = 0; i < out.n; ++i) {
            printf("%s\n", out.lines[i]);
        }
        fflush(stdout);
    }
    return 0;
}
