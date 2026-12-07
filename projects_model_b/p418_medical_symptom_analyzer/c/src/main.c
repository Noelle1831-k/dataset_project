#include "common.h"

static Registry g_registry;
static Journal g_journal;

static bool dispatch(char *tokens[], int ntok) {
    char *verb = tokens[0];
    char *args[P418_MAX_TOKENS];
    int nargs = ntok - 1;
    int i;
    for (i = 1; i < ntok; i++) args[i - 1] = tokens[i];
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) return true;
    if (strcmp(verb, "REGISTER") == 0) {
        ops_register(&g_registry, &g_journal, args, nargs, stdout);
    } else if (strcmp(verb, "UPDATE") == 0) {
        ops_update(&g_registry, &g_journal, args, nargs, stdout);
    } else if (strcmp(verb, "REMOVE") == 0) {
        ops_remove(&g_registry, &g_journal, args, nargs, stdout);
    } else if (strcmp(verb, "ANALYZE") == 0) {
        srch_analyze(&g_registry, args, nargs, stdout);
    } else if (strcmp(verb, "FILTER") == 0) {
        srch_filter(&g_registry, args, nargs, stdout);
    } else if (strcmp(verb, "ROLLBACK") == 0) {
        ops_rollback(&g_registry, &g_journal, args, nargs, stdout);
    } else if (strcmp(verb, "REPORT") == 0) {
        if (nargs == 0) {
            met_report(&g_registry, stdout);
        } else {
            printf("ERR SYNTAX\n");
        }
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
    return false;
}

int main(void) {
    char line[P418_MAX_LINE];
    char *tokens[P418_MAX_TOKENS];
    reg_init(&g_registry);
    jrn_init(&g_journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntok = lex_tokenize(line, tokens, P418_MAX_TOKENS);
        if (ntok == 0) continue;
        if (dispatch(tokens, ntok)) break;
    }
    return 0;
}
