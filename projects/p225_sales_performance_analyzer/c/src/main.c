#include "app.h"

void dispatch(Store *store, History *history, int argc, char *argv[]) {
    const char *cmd = argv[0];
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(store, history, argc, argv);
        return;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        cmd_update(store, history, argc, argv);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_delete(store, history, argc, argv);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(store, history, argc);
        return;
    }
    if (strcmp(cmd, "GET") == 0) {
        cmd_get(store, argc, argv);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        cmd_list(store, argc, argv);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(store, argc, argv);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(store, argc, argv);
        return;
    }
    fail("SYNTAX");
}

int run(void) {
    static Store store;
    static History history;
    char buffer[4096];
    char *tokens[TOKEN_MAX];
    store_init(&store);
    history_init(&history);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        int argc = split_tokens(buffer, tokens, TOKEN_MAX);
        if (argc == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (setjmp(g_error_env) == 0) {
            dispatch(&store, &history, argc, tokens);
        } else {
            printf("ERR %s\n", g_error_code);
        }
    }
    return 0;
}

int main(void) {
    int code = run();
    return code;
}
