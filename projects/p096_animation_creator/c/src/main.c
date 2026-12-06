#include "app.h"

static void dispatch(Store *store, History *history, char **tokens, int count) {
    char *cmd = tokens[0];
    char **args = tokens + 1;
    int argc = count - 1;
    if (strcmp(cmd, "DEF") == 0) {
        cmd_def(store, history, args, argc);
        return;
    }
    if (strcmp(cmd, "KEY") == 0) {
        cmd_key(store, history, args, argc);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_del(store, history, args, argc);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        cmd_query(store, args, argc);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        cmd_list(store, args, argc);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(store, args, argc);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(store, args, argc);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 0) {
            printf("ERR ARG\n");
            return;
        }
        history_undo(store, history);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static Store store;
    static History history;
    static char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    return 0;
}
