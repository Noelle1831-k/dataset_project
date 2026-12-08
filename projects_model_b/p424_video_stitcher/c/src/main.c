#include "common.h"

static Registry registry;
static Journal journal;

static void route(const char *command, const Args *args, char out[], size_t cap) {
    if (strcmp(command, "REGISTER") == 0) ops_register(&registry, &journal, args, out, cap);
    else if (strcmp(command, "UPDATE") == 0) ops_update(&registry, &journal, args, out, cap);
    else if (strcmp(command, "REMOVE") == 0) ops_remove(&registry, &journal, args, out, cap);
    else if (strcmp(command, "STITCH") == 0) ops_stitch(&registry, &journal, args, out, cap);
    else if (strcmp(command, "INSPECT") == 0) ops_inspect(&registry, &journal, args, out, cap);
    else if (strcmp(command, "QUERY") == 0) srch_query(&registry, args, out, cap);
    else if (strcmp(command, "ROLLBACK") == 0) {
        static const char *allowed[1] = {"steps"};
        int64_t steps;
        if (!lex_only(args, allowed, 1) || !lex_has(args, "steps")) {
            snprintf(out, cap, "ERR SYNTAX"); return;
        }
        if (!lex_bounded(lex_get(args, "steps", ""), 1, 256, &steps)) {
            snprintf(out, cap, "ERR ARG"); return;
        }
        StatusCode status = jrn_rollback(&journal, &registry, (int)steps, out, cap);
        if (status == ST_BAD_ARG) snprintf(out, cap, "ERR ARG");
        else if (status == ST_EMPTY) snprintf(out, cap, "ERR RANGE");
    } else snprintf(out, cap, "ERR UNKNOWN");
}

int main(void) {
    char raw[4096], out[OUT_CAP];
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_CAP];
    int token_count = 0;
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Args args;
        bool parsed;
        if (lex_tokens(raw, tokens, LEX_MAX_TOKENS, &token_count) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (token_count == 0) continue;
        const char *command = tokens[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        if (strcmp(command, "INSPECT") == 0 && token_count == 2 && strcmp(tokens[1], "history") == 0) {
            memset(&args, 0, sizeof(args));
            parsed = true;
        } else {
            parsed = lex_parse_args(&tokens[1], token_count - 1, &args);
        }
        if (!parsed) {
            printf("ERR SYNTAX\n");
            continue;
        }
        route(command, &args, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
