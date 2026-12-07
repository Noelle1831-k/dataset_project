#include "app.h"

static bool is_mutator(const char *cmd) {
    return strcmp(cmd, "SUITE") == 0 || strcmp(cmd, "ADD") == 0 || strcmp(cmd, "UPD") == 0 ||
           strcmp(cmd, "DEL") == 0 || strcmp(cmd, "GEN") == 0;
}

static void dispatch_mutation(Store *store, const char *cmd, char tokens[][MAX_TOKEN], int n, char *out) {
    if (strcmp(cmd, "SUITE") == 0) {
        op_suite(store, tokens, n, out);
    } else if (strcmp(cmd, "ADD") == 0) {
        op_add(store, tokens, n, out);
    } else if (strcmp(cmd, "UPD") == 0) {
        op_upd(store, tokens, n, out);
    } else if (strcmp(cmd, "DEL") == 0) {
        op_del(store, tokens, n, out);
    } else {
        op_gen(store, tokens, n, out);
    }
}

void commit(Store *store, History *history, char tokens[][MAX_TOKEN], int n, char *out) {
    Store trial = *store;
    dispatch_mutation(&trial, tokens[0], tokens, n, out);
    if (strncmp(out, "ERR", 3) == 0) {
        return;
    }
    history_push(history, store, tokens[0]);
    *store = trial;
}

void route(Store *store, History *history, char tokens[][MAX_TOKEN], int n, char *out) {
    const char *cmd = tokens[0];
    if (is_mutator(cmd)) {
        commit(store, history, tokens, n, out);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (n != 1) {
            strcpy(out, "ERR ARG");
            return;
        }
        Store restored;
        if (!history_undo(history, &restored)) {
            strcpy(out, "ERR STATE");
            return;
        }
        *store = restored;
        snprintf(out, OUT_CAP, "OK UNDO %d", history_depth(history));
        return;
    }
    if (strcmp(cmd, "QUERY") != 0) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    if (n < 3) {
        strcpy(out, "ERR ARG");
        return;
    }
    const char *sub = tokens[2];
    if (strcmp(sub, "LIST") == 0) {
        op_list(store, tokens, n, out);
    } else if (strcmp(sub, "FIND") == 0) {
        op_find(store, tokens, n, out);
    } else if (strcmp(sub, "TOP") == 0) {
        op_top(store, tokens, n, out);
    } else if (strcmp(sub, "STATS") == 0) {
        op_stats(store, tokens, n, out);
    } else if (strcmp(sub, "EXPORT") == 0) {
        op_export(store, tokens, n, out);
    } else {
        strcpy(out, "ERR MODE");
    }
}

int main(void) {
    static Store store;
    static History history;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int n = tokenize(line, tokens);
        if (n == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        char out[OUT_CAP];
        out[0] = '\0';
        route(&store, &history, tokens, n, out);
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    return 0;
}
