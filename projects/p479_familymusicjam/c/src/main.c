#include "app.h"

void dispatch_line(Store *store, History *hist, char *tokens[], int n) {
    char head[16];
    to_upper_copy(tokens[0], head, sizeof(head));
    if (strcmp(head, "ADD") == 0) {
        cmd_add(store, hist, tokens, n);
        return;
    }
    if (strcmp(head, "SET") == 0) {
        cmd_set(store, hist, tokens, n);
        return;
    }
    if (strcmp(head, "DEL") == 0) {
        cmd_del(store, hist, tokens, n);
        return;
    }
    if (strcmp(head, "UNDO") == 0) {
        cmd_undo(store, hist, tokens, n);
        return;
    }
    if (strcmp(head, "LIST") == 0) {
        cmd_list(store, tokens, n);
        return;
    }
    if (strcmp(head, "MIX") == 0) {
        cmd_mix(store, tokens, n);
        return;
    }
    if (strcmp(head, "STATS") == 0) {
        cmd_stats(store, tokens, n);
        return;
    }
    printf("ERR %s\n", ERR_SYNTAX);
}

int main(void) {
    Store store;
    History hist;
    char line[4096];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int n = split_tokens(line, tokens, MAX_TOKENS);
        char head[16];
        if (n < 0) {
            printf("ERR %s\n", ERR_SYNTAX);
            continue;
        }
        if (n == 0) {
            continue;
        }
        to_upper_copy(tokens[0], head, sizeof(head));
        if (strcmp(head, "QUIT") == 0 || strcmp(head, "EOF") == 0) {
            break;
        }
        dispatch_line(&store, &hist, tokens, n);
    }
    store_free(&store);
    history_free(&hist);
    return 0;
}
