#include "common.h"

static Engine ENGINE_STATE;

static int cmd_is_stop(const char *verb)
{
    return strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0 || strcmp(verb, "EOF") == 0;
}

static int cmd_is_known(const char *verb)
{
    static const char *const VERBS[7] = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
                                         "FILTER", "LEADERBOARD", "REPORT"};
    for (int index = 0; index < 7; index++) {
        if (strcmp(verb, VERBS[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

int main(void)
{
    char line[LINE_MAX_CHARS];
    char verb[24];
    LexTokens tokens;
    LexFields fields;
    OutBuf out;

    ops_init(&ENGINE_STATE);
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (lex_split(line, &tokens) == 0) {
            continue;
        }
        out.count = 0;
        if (!lex_verb(&tokens, verb, sizeof verb)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (cmd_is_stop(verb)) {
            break;
        }
        if (!cmd_is_known(verb)) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        LexTokens rest;
        rest.count = 0;
        for (int index = 1; index < tokens.count; index++) {
            snprintf(rest.tokens[rest.count], LEX_TOKEN_MAX, "%s", tokens.tokens[index]);
            rest.count++;
        }
        if (!lex_pairs(&rest, &fields)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        StatusCode status = ops_dispatch(&ENGINE_STATE, verb, &fields, &out);
        if (status == ST_OK) {
            for (int index = 0; index < out.count; index++) {
                printf("%s\n", out.lines[index]);
            }
        } else {
            printf("ERR %s\n", lex_status_code(status));
        }
    }
    return 0;
}
