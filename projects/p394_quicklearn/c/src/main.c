#include "app.h"

void dispatch(Store *store, History *hist, char *tokens[], int count) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        cmd_update(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_delete(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        cmd_top(store, tokens, count);
        return;
    }
    if (strcmp(cmd, "PLAN") == 0) {
        cmd_plan(store, tokens, count);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(store, tokens, count);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(store, hist, tokens, count);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store store;
    History hist;
    store_init(&store);
    history_init(&hist);
    char line[LINE_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = tokenize_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, count);
    }
    history_free(&hist);
    store_free(&store);
    return 0;
}
