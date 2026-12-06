#include "app.h"

void dispatch(const TokenList *tokens, Store *st, History *hist) {
    const char *name = tokens->tokens[0];
    if (token_equals_ci(name, "ADD")) {
        cmd_add(tokens, st, hist);
    } else if (token_equals_ci(name, "UPDATE")) {
        cmd_update(tokens, st, hist);
    } else if (token_equals_ci(name, "REMOVE")) {
        cmd_remove(tokens, st, hist);
    } else if (token_equals_ci(name, "QUARANTINE")) {
        cmd_quarantine(tokens, st, hist);
    } else if (token_equals_ci(name, "SCAN")) {
        cmd_scan(tokens, st);
    } else if (token_equals_ci(name, "LIST")) {
        cmd_list(tokens, st);
    } else if (token_equals_ci(name, "TOP")) {
        cmd_top(tokens, st);
    } else if (token_equals_ci(name, "STATS")) {
        cmd_stats(tokens, st);
    } else if (token_equals_ci(name, "UNDO")) {
        apply_undo(st, hist);
    } else {
        emit_error("UNKNOWN_CMD");
    }
}

int main(void) {
    Store st;
    History hist;
    TokenList tokens;
    char line[1024];
    store_init(&st);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (token_equals_ci(tokens.tokens[0], "QUIT")) {
            break;
        }
        dispatch(&tokens, &st, &hist);
    }
    return 0;
}
