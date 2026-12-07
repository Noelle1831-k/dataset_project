#include "app.h"

static void dispatch(Store *st, History *hist, const char *cmd, const Tokens *args) {
    if (strcmp(cmd, "ADD") == 0) {
        op_add(st, hist, args);
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        op_upd(st, hist, args);
        return;
    }
    if (strcmp(cmd, "RETAG") == 0) {
        op_retag(st, hist, args);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        op_del(st, hist, args);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        op_undo(st, hist);
        return;
    }
    if (strcmp(cmd, "GET") == 0) {
        op_get(st, args);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        op_top(st, args);
        return;
    }
    if (strcmp(cmd, "SEARCH") == 0) {
        op_search(st, args);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        op_stats(st, args);
        return;
    }
    if (strcmp(cmd, "WRAP") == 0) {
        op_wrap(st, args);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Store st;
    History hist;
    store_init(&st);
    hist.count = 0;
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.words[0], "QUIT") == 0) {
            break;
        }
        Tokens args;
        args.count = tokens.count - 1;
        for (int i = 1; i < tokens.count; i++) {
            strcpy(args.words[i - 1], tokens.words[i]);
        }
        dispatch(&st, &hist, tokens.words[0], &args);
    }
    return 0;
}
