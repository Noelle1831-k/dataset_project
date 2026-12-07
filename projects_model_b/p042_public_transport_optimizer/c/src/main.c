#include "common.h"
static Registry registry;
static Journal journal;
static int dispatch(const char *command, const TokenVec *tokens, char *out) {
    if (strcmp(command, "REGISTER") == 0) return ops_register(&registry, &journal, tokens, out);
    if (strcmp(command, "UPDATE") == 0) return ops_update(&registry, &journal, tokens, out);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(&registry, &journal, tokens, out);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(&registry, &journal, tokens, out);
    if (strcmp(command, "FILTER") == 0) return srch_filter(&registry, tokens, out);
    if (strcmp(command, "RANK") == 0) return srch_rank(&registry, tokens, out);
    if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 1) return ST_BAD_ARG;
        return met_report(&registry, &journal, out);
    }
    return ST_SYNTAX;
}
int main(void) {
    char line[MAX_LINE];
    char out[OUT_SIZE];
    reg_init(&registry);
    jrn_init(&journal, &registry);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenVec tokens;
        int status = lex_tokenize(line, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_text(status));
            continue;
        }
        if (tokens.count == 0) continue;
        char command[32];
        snprintf(command, sizeof(command), "%s", tokens.items[0]);
        lex_upper(command);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        status = dispatch(command, &tokens, out);
        if (status == ST_OK) printf("%s\n", out);
        else printf("ERR %s\n", dom_status_text(status));
    }
    return 0;
}
