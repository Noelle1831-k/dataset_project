#include "app.h"

static void upper_copy(char *dst, const char *src, int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i + 1 < maxLen) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

void dispatch(Store *store, History *history, char **tokens, int count, Result *res) {
    char cmd[16];
    upper_copy(cmd, tokens[0], (int)sizeof(cmd));
    if (strcmp(cmd, "ADD") == 0) {
        handle_add(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "LOG") == 0) {
        handle_log(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        handle_update(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "RESOLVE") == 0) {
        handle_resolve(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        handle_del(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        handle_list(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        handle_rank(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        handle_stats(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "TREND") == 0) {
        handle_trend(store, history, tokens, count, res);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        history_undo(store, history, count, res);
        return;
    }
    res_err(res, "CMD");
}

int main(void) {
    Store store;
    History history;
    static Result res;
    char line[2048];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char cmd[16];
        upper_copy(cmd, tokens[0], (int)sizeof(cmd));
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        res_reset(&res);
        dispatch(&store, &history, tokens, count, &res);
        for (int i = 0; i < res.count; i += 1) {
            printf("%s\n", res.lines[i]);
        }
    }
    return 0;
}
