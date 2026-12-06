#include "app.h"

static int dispatch(Store *store, History *history, char **tokens, int count,
                    char *out, int cap, Error *err) {
    const char *command = tokens[0];
    char **argv = tokens + 1;
    int argc = count - 1;
    if (strcmp(command, "ADD") == 0) {
        return cmd_add(store, history, argv, argc, out, cap, err);
    }
    if (strcmp(command, "UPD") == 0) {
        return cmd_update(store, history, argv, argc, out, cap, err);
    }
    if (strcmp(command, "DEL") == 0) {
        return cmd_delete(store, history, argv, argc, out, cap, err);
    }
    if (strcmp(command, "LOG") == 0) {
        return cmd_log(store, history, argv, argc, out, cap, err);
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!need_args(argc, 0, err)) {
            return 0;
        }
        return cmd_undo(store, history, out, cap, err);
    }
    if (strcmp(command, "LIST") == 0) {
        if (!need_args(argc, 0, err)) {
            return 0;
        }
        return list_lines(store, out, cap, err);
    }
    if (strcmp(command, "TOP") == 0) {
        return cmd_top(store, argv, argc, out, cap, err);
    }
    if (strcmp(command, "SEARCH") == 0) {
        return cmd_search(store, argv, argc, out, cap, err);
    }
    if (strcmp(command, "PLAN") == 0) {
        return cmd_plan(store, argv, argc, out, cap, err);
    }
    if (strcmp(command, "STATS") == 0) {
        if (!need_args(argc, 0, err)) {
            return 0;
        }
        return cmd_stats(store, out, cap, err);
    }
    return set_error(err, "ERR SYNTAX");
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[OUT_CAP];
    char *tokens[MAX_TOKENS];
    char out[OUT_CAP];
    Error err;
    err.code[0] = '\0';
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        if (dispatch(&store, &history, tokens, count, out, OUT_CAP, &err)) {
            printf("%s\n", out);
        } else {
            printf("%s\n", err.code);
        }
    }
    return 0;
}
