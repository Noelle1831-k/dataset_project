#include "app.h"

void dispatch(char **tok, int count, Store *store, History *hist) {
    const char *command = tok[0];
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, hist, tok, count);
    } else if (strcmp(command, "UPDATE") == 0) {
        cmd_update(store, hist, tok, count);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(store, hist, tok, count);
    } else if (strcmp(command, "COMPUTE") == 0) {
        cmd_compute(store, tok, count);
    } else if (strcmp(command, "TOP") == 0) {
        cmd_top(store, tok, count);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, tok, count);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, tok, count);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, hist);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    char line[8192];
    char *tokens[TOKEN_MAX];
    Store *store = store_new();
    History hist;
    if (store == NULL) {
        return 0;
    }
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 ||
            strcmp(tokens[0], "EXIT") == 0) {
            break;
        }
        dispatch(tokens, count, store, &hist);
    }
    history_clear(&hist);
    store_free(store);
    return 0;
}
