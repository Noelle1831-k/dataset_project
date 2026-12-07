#include "common.h"
static void handle_filter(Operations *ops, char **args, int count) {
    if (count != 3) { printf("ERR SYNTAX\n"); return; }
    char symptom[FIELD_MAX + 1]; int64_t low = 0, high = 0;
    if (!lex_word(args[0], symptom) || !lex_int(args[1], MIN_SEVERITY, MAX_SEVERITY, &low) ||
        !lex_int(args[2], MIN_SEVERITY, MAX_SEVERITY, &high) || low > high) { printf("ERR ARG\n"); return; }
    srch_filter(ops->reg, symptom, low, high);
}
static void handle_leaderboard(Operations *ops, char **args, int count) {
    if (count != 1) { printf("ERR SYNTAX\n"); return; }
    int64_t top_k = 0;
    if (!lex_int(args[0], 1, LEADERBOARD_MAX, &top_k)) { printf("ERR ARG\n"); return; }
    srch_leaderboard(ops->reg, top_k);
}
static void handle_report(Operations *ops, char **args, int count) {
    if (count != 1) { printf("ERR SYNTAX\n"); return; }
    char upper[FIELD_MAX + 1]; size_t length = strlen(args[0]);
    if (length > FIELD_MAX) { printf("ERR ARG\n"); return; }
    for (size_t i = 0; i <= length; ++i) upper[i] = (char)toupper((unsigned char)args[0][i]);
    if (strcmp(upper, "ALL") == 0) { met_report(ops->reg, "ALL"); return; }
    char symptom[FIELD_MAX + 1];
    if (!lex_word(args[0], symptom)) { printf("ERR ARG\n"); return; }
    met_report(ops->reg, symptom);
}
int main(void) {
    Registry registry; Journal journal; Operations ops;
    reg_init(&registry); jrn_init(&journal);
    ops.reg = &registry; ops.jrn = &journal;
    char line[8192]; char *tokens[TOKEN_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_split(line, tokens, TOKEN_MAX);
        if (count == 0) continue;
        char command[13];
        if (!lex_command(tokens[0], command)) { printf("ERR SYNTAX\n"); continue; }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        char **args = tokens + 1; int argc = count - 1;
        if (strcmp(command, "LOG") == 0) ops_log(&ops, args, argc);
        else if (strcmp(command, "UPDATE") == 0) ops_update(&ops, args, argc);
        else if (strcmp(command, "REMOVE") == 0) ops_remove(&ops, args, argc);
        else if (strcmp(command, "INSPECT") == 0) ops_inspect(&ops, args, argc);
        else if (strcmp(command, "ROLLBACK") == 0) ops_rollback(&ops, args, argc);
        else if (strcmp(command, "FILTER") == 0) handle_filter(&ops, args, argc);
        else if (strcmp(command, "LEADERBOARD") == 0) handle_leaderboard(&ops, args, argc);
        else if (strcmp(command, "REPORT") == 0) handle_report(&ops, args, argc);
        else printf("ERR SYNTAX\n");
    }
    reg_free(&registry); jrn_free(&journal);
    return 0;
}
