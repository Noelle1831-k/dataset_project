#include "app.h"

/* Command router and the stdin -> stdout line loop. */

void dispatch(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        cmd_update(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_delete(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "BUDGET") == 0) {
        cmd_budget(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(store, hist, tokens, count);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        cmd_list(store, tokens, count);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        cmd_top(store, tokens, count);
        return;
    }
    if (strcmp(cmd, "REPORT") == 0) {
        cmd_report(store, tokens, count);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(store, tokens, count);
        return;
    }
    printf("ERR SYNTAX\n");
}

int run_loop(void) {
    Store store;
    Hist hist;
    char line[1024];
    char tokens[MAX_TOKENS][TOKEN_LEN];

    store_init(&store);
    hist_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, count);
    }
    return 0;
}

int main(void) {
    return run_loop();
}
