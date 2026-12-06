#include "app.h"

static void dispatch(Store *store, History *history, char **tokens, int argc) {
    const char *command = tokens[0];
    char **args = tokens + 1;
    int nargs = argc - 1;
    if (strcmp(command, "ADD") == 0) {
        apply_add(store, history, args, nargs);
    } else if (strcmp(command, "UPD") == 0) {
        apply_upd(store, history, args, nargs);
    } else if (strcmp(command, "DEL") == 0) {
        apply_del(store, history, args, nargs);
    } else if (strcmp(command, "GET") == 0) {
        handle_get(store, args, nargs);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(store, args, nargs);
    } else if (strcmp(command, "TOP") == 0) {
        handle_top(store, args, nargs);
    } else if (strcmp(command, "STAT") == 0) {
        handle_stat(store, args, nargs);
    } else if (strcmp(command, "UNDO") == 0) {
        history_undo(history, store);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Store store;
    History history;
    char line[MAX_LINE];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int argc = tokenize(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, argc);
    }
    history_free(&history);
    return 0;
}
