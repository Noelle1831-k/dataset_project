#include "common.h"
static void emit_status(StatusCode status) {
    if (status == ST_DUPLICATE) printf("ERR DUPLICATE\n");
    else if (status == ST_NOT_FOUND) printf("ERR NOT_FOUND\n");
    else if (status == ST_EMPTY) printf("ERR EMPTY\n");
    else if (status == ST_UNKNOWN) printf("ERR UNKNOWN\n");
    else printf("ERR BAD_ARG\n");
}
static int any_token(const char *text) {
    return strcmp(text, "any") == 0 || strcmp(text, "ANY") == 0;
}
static int handle(const char *command, const TokenList *tokens, OpsContext *ctx) {
    int argc = tokens->count - 1;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return 0;
    if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0) {
        if (argc != 4) { emit_status(ST_BAD_ARG); return 1; }
        char pid[FM_MAX_PID], city[FM_MAX_WORD];
        StringList list;
        int age = 0;
        if (!lex_id(tokens->tokens[1], pid, sizeof(pid)) || !lex_int(tokens->tokens[2], FM_MIN_AGE, FM_MAX_AGE, &age) ||
            !lex_word(tokens->tokens[3], city, sizeof(city)) || !lex_interests(tokens->tokens[4], &list)) {
            emit_status(ST_BAD_ARG); return 1;
        }
        StatusCode status = strcmp(command, "REGISTER") == 0 ? ops_register(ctx, pid, age, city, &list)
                                                             : ops_update(ctx, pid, age, city, &list);
        if (status == ST_OK) printf("OK %s %s\n", command, pid); else emit_status(status);
    } else if (strcmp(command, "REMOVE") == 0) {
        char pid[FM_MAX_PID];
        if (argc != 1 || !lex_id(tokens->tokens[1], pid, sizeof(pid))) { emit_status(ST_BAD_ARG); return 1; }
        StatusCode status = ops_remove(ctx, pid);
        if (status == ST_OK) printf("OK REMOVE %s\n", pid); else emit_status(status);
    } else if (strcmp(command, "MATCH") == 0) {
        char pid[FM_MAX_PID];
        int limit = 0;
        if (argc != 2 || !lex_id(tokens->tokens[1], pid, sizeof(pid)) || !lex_int(tokens->tokens[2], 1, 10, &limit)) {
            emit_status(ST_BAD_ARG); return 1;
        }
        if (reg_find_const(ctx->reg, pid) == NULL) { emit_status(ST_NOT_FOUND); return 1; }
        MatchRow rows[FM_MAX_PROFILES];
        int count = srch_rank(ctx->reg, pid, rows, FM_MAX_PROFILES);
        met_print_matches(rows, count, limit);
    } else if (strcmp(command, "FILTER") == 0) {
        int low = 0, high = 0;
        if (argc != 4 || !lex_int(tokens->tokens[1], 0, 120, &low) || !lex_int(tokens->tokens[2], 0, 120, &high) || low > high) {
            emit_status(ST_BAD_ARG); return 1;
        }
        char city[FM_MAX_WORD] = "", interest[FM_MAX_WORD] = "";
        if (!any_token(tokens->tokens[3]) && !lex_word(tokens->tokens[3], city, sizeof(city))) { emit_status(ST_BAD_ARG); return 1; }
        if (!any_token(tokens->tokens[4]) && !lex_word(tokens->tokens[4], interest, sizeof(interest))) { emit_status(ST_BAD_ARG); return 1; }
        Profile selected[FM_MAX_PROFILES];
        int count = srch_filter(ctx->reg, low, high, city, interest, selected, FM_MAX_PROFILES);
        met_print_filter(selected, count);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        int steps = 0, applied = 0, remaining = 0;
        if (argc != 1 || !lex_int(tokens->tokens[1], 0, 100, &steps)) { emit_status(ST_BAD_ARG); return 1; }
        StatusCode status = ops_rollback(ctx, steps, &applied, &remaining);
        if (status == ST_OK) printf("ROLLBACK %d %d\n", applied, remaining); else emit_status(status);
    } else if (strcmp(command, "REPORT") == 0) {
        if (argc != 0) { emit_status(ST_BAD_ARG); return 1; }
        Metrics metrics;
        met_compute(ctx->reg, &metrics);
        met_print_report(&metrics);
    } else { emit_status(ST_UNKNOWN); }
    return 1;
}
int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OpsContext ctx = { &registry, &journal };
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        TokenList tokens;
        if (!lex_tokenize(line, &tokens)) { emit_status(ST_BAD_ARG); continue; }
        if (tokens.count == 0) continue;
        char command[FM_MAX_WORD];
        size_t length = strlen(tokens.tokens[0]);
        if (length >= sizeof(command)) { emit_status(ST_BAD_ARG); continue; }
        for (size_t index = 0; index <= length; index++) command[index] = (char)toupper((unsigned char)tokens.tokens[0][index]);
        if (!handle(command, &tokens, &ctx)) break;
    }
    return 0;
}
