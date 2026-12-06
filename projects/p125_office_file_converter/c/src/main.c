#include "app.h"

static int dispatch(Store *store, History *history, char **tokens, int ntok,
                    const char **err) {
    char name[16];
    char **args = &tokens[1];
    int nargs = ntok - 1;
    to_upper_copy(tokens[0], name, sizeof(name));
    if (strcmp(name, "ADD") == 0) {
        return cmd_add(store, history, args, nargs, err);
    }
    if (strcmp(name, "SET") == 0) {
        return cmd_set(store, history, args, nargs, err);
    }
    if (strcmp(name, "RUN") == 0) {
        return cmd_run(store, history, args, nargs, err);
    }
    if (strcmp(name, "DEL") == 0) {
        return cmd_del(store, history, args, nargs, err);
    }
    if (strcmp(name, "UNDO") == 0) {
        if (expect_args(nargs, 0, err) != 0) {
            return -1;
        }
        return undo(store, history, err);
    }
    if (strcmp(name, "LIST") == 0) {
        return cmd_list(store, args, nargs, err);
    }
    if (strcmp(name, "RANK") == 0) {
        return cmd_rank(store, args, nargs, err);
    }
    if (strcmp(name, "STATS") == 0) {
        return cmd_stats(store, args, nargs, err);
    }
    *err = "SYNTAX";
    return -1;
}

int main(void) {
    Store *store = store_create();
    History *history = history_create();
    char line[MAX_LINE];
    bool finished = false;
    if (store == NULL || history == NULL) {
        store_destroy(store);
        history_destroy(history);
        return 0;
    }
    while (!finished && fgets(line, (int)sizeof(line), stdin) != NULL) {
        char copy[MAX_LINE];
        char *tokens[MAX_TOKENS];
        char name[16];
        const char *err = NULL;
        int ntok = 0;
        snprintf(copy, sizeof(copy), "%s", line);
        ntok = tokenize_line(copy, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        to_upper_copy(tokens[0], name, sizeof(name));
        if (strcmp(name, "QUIT") == 0) {
            finished = true;
            continue;
        }
        if (dispatch(store, history, tokens, ntok, &err) != 0) {
            if (err == NULL) {
                err = "SYNTAX";
            }
            printf("ERR %s\n", err);
        }
    }
    store_destroy(store);
    history_destroy(history);
    return 0;
}
