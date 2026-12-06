#include "app.h"

static void handle_undo(Store *store, History *hist, char *args[], int nargs) {
    (void)args;
    if (nargs != 0) {
        fail(ERR_SYNTAX);
        return;
    }
    char label[40];
    if (!history_undo(hist, store, label, sizeof(label))) {
        fail(ERR_NO_HISTORY);
        return;
    }
    printf("OK UNDO %s\n", label);
}

static void dispatch(Store *store, History *hist, char *tokens[], int ntokens) {
    char *command = tokens[0];
    char *args[MAX_TOKENS];
    int nargs = ntokens - 1;
    for (int i = 0; i < nargs; i += 1) {
        args[i] = tokens[i + 1];
    }
    if (strcmp(command, "CREATE") == 0) {
        handle_create(store, hist, args, nargs);
    } else if (strcmp(command, "INSERT") == 0) {
        handle_insert(store, hist, args, nargs);
    } else if (strcmp(command, "UPDATE") == 0) {
        handle_update(store, hist, args, nargs);
    } else if (strcmp(command, "DELETE") == 0) {
        handle_delete(store, hist, args, nargs);
    } else if (strcmp(command, "FILTER") == 0) {
        handle_filter(store, hist, args, nargs);
    } else if (strcmp(command, "SORT") == 0) {
        handle_sort(store, hist, args, nargs);
    } else if (strcmp(command, "GROUP") == 0) {
        handle_group(store, hist, args, nargs);
    } else if (strcmp(command, "TOP") == 0) {
        handle_top(store, hist, args, nargs);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(store, hist, args, nargs);
    } else if (strcmp(command, "TABLES") == 0) {
        handle_tables(store, hist, args, nargs);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, hist, args, nargs);
    } else {
        fail(ERR_UNKNOWN_CMD);
    }
}

int main(void) {
    char line[4096];
    Store store;
    History hist;
    store_init(&store);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntokens = tokenize(line, tokens, MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (ntokens > 1) {
                fail(ERR_SYNTAX);
            }
            break;
        }
        dispatch(&store, &hist, tokens, ntokens);
    }
    history_free(&hist);
    store_clear(&store);
    return 0;
}
