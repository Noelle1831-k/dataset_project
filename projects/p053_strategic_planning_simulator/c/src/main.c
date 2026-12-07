#include "app.h"

static void upper_word(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
        i += 1;
    }
}

static void do_init(Store *store, History *history, char **args, int n) {
    if (n != 1) {
        printf("ERR ARG\n");
        return;
    }
    long long budget = 0;
    if (!parse_int(args[0], &budget)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(budget, 0, 1000000000)) {
        printf("ERR RANGE\n");
        return;
    }
    history_clear(history);
    store_init(store, budget);
    printf("OK INIT\n");
}

static void do_undo(Store *store, History *history, char **args, int n) {
    (void)args;
    if (n != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!history_undo(history, store)) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("OK UNDO\n");
}

static void run_mutation(Store *store, History *history, const char *cmd, char **args, int n) {
    Snapshot snap = snapshot_take(store);
    char out[64];
    copy_str(out, sizeof(out), "");
    if (strcmp(cmd, "ADD") == 0) {
        op_add(store, args, n, out);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        op_update(store, args, n, out);
    } else if (strcmp(cmd, "DELETE") == 0) {
        op_delete(store, args, n, out);
    } else {
        op_step(store, args, n, out);
    }
    if (strncmp(out, "ERR", 3) == 0) {
        printf("%s\n", out);
        snapshot_free(&snap);
        return;
    }
    history_push(history, &snap);
    printf("%s\n", out);
}

int main(void) {
    Store store;
    History history;
    store_init(&store, 0);
    history_init(&history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int n = split_ws(line, tokens, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        char cmd[32];
        copy_str(cmd, sizeof(cmd), tokens[0]);
        upper_word(cmd);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        char *args[MAX_TOKENS];
        int i = 1;
        while (i < n) {
            args[i - 1] = tokens[i];
            i += 1;
        }
        int argc = n - 1;
        if (strcmp(cmd, "INIT") == 0) {
            do_init(&store, &history, args, argc);
        } else if (strcmp(cmd, "UNDO") == 0) {
            do_undo(&store, &history, args, argc);
        } else if (strcmp(cmd, "ADD") == 0 || strcmp(cmd, "UPDATE") == 0 ||
                   strcmp(cmd, "DELETE") == 0 || strcmp(cmd, "STEP") == 0) {
            run_mutation(&store, &history, cmd, args, argc);
        } else if (strcmp(cmd, "LIST") == 0) {
            op_list(&store, args, argc);
        } else if (strcmp(cmd, "QUERY") == 0) {
            op_query(&store, args, argc);
        } else if (strcmp(cmd, "TOP") == 0) {
            op_top(&store, args, argc);
        } else if (strcmp(cmd, "EVAL") == 0) {
            op_eval(&store, args, argc);
        } else if (strcmp(cmd, "STATS") == 0) {
            op_stats(&store, args, argc);
        } else {
            printf("ERR CMD\n");
        }
    }
    history_clear(&history);
    return 0;
}
