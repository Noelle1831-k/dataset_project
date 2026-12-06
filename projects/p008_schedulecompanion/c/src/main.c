#include "app.h"

void dispatch(Store *store, History *history, const TokenList *tokens) {
    const char *command = tokens->tokens[0];
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, history, tokens);
    } else if (strcmp(command, "SET") == 0) {
        cmd_set(store, history, tokens);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(store, history, tokens);
    } else if (strcmp(command, "ALLOC") == 0) {
        cmd_alloc(store, history, tokens);
    } else if (strcmp(command, "PROGRESS") == 0) {
        cmd_progress(store, history, tokens);
    } else if (strcmp(command, "RECOMMEND") == 0) {
        cmd_recommend(store, tokens);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, tokens);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, tokens);
    } else if (strcmp(command, "REPORT") == 0) {
        cmd_report(store, tokens);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, history, tokens);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    Store store;
    History history;
    char line[LINE_BUF];
    if (!store_init(&store)) {
        return 1;
    }
    if (!history_init(&history, store.capacity)) {
        store_destroy(&store);
        return 1;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *newline = strchr(line, '\n');
        TokenList tokens;
        if (newline != NULL) {
            *newline = '\0';
        }
        if (line_is_blank(line)) {
            continue;
        }
        if (split_tokens(line, &tokens) == 0) {
            continue;
        }
        if (strcmp(tokens.tokens[0], "QUIT") == 0 || strcmp(tokens.tokens[0], "EOF") == 0) {
            break;
        }
        dispatch(&store, &history, &tokens);
    }
    history_destroy(&history);
    store_destroy(&store);
    return 0;
}
