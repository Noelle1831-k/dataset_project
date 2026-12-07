#include "app.h"

static int is_mutating(const char *cmd) {
    if (strcmp(cmd, "PALETTE") == 0 || strcmp(cmd, "ADD") == 0) {
        return 1;
    }
    if (strcmp(cmd, "DEL") == 0 || strcmp(cmd, "MOVE") == 0) {
        return 1;
    }
    if (strcmp(cmd, "DUP") == 0) {
        return 1;
    }
    return 0;
}

int main(void) {
    Store store;
    History hist;
    store_init(&store);
    hist_init(&hist);
    char raw[4096];
    while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
        Tokens toks;
        if (tokenize_line(raw, &toks) == 0) {
            continue;
        }
        char cmd[TOKEN_LEN];
        upper_copy(toks.tok[0], cmd, sizeof(cmd));
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        if (is_mutating(cmd)) {
            Store snap;
            store_init(&snap);
            store_clone(&store, &snap);
            char line[LINE_LEN];
            int ok = mut_dispatch(&store, cmd, &toks, line);
            if (ok) {
                hist_commit(&hist, &snap);
            }
            store_free(&snap);
            printf("%s\n", line);
            continue;
        }
        if (strcmp(cmd, "UNDO") == 0) {
            char line[LINE_LEN];
            hist_handle(&store, &hist, &toks, line);
            printf("%s\n", line);
            continue;
        }
        if (strcmp(cmd, "SHOW") == 0) {
            query_handle(&store, &toks);
            continue;
        }
        if (strcmp(cmd, "RANK") == 0) {
            rank_handle(&store, &toks);
            continue;
        }
        if (strcmp(cmd, "STATS") == 0) {
            stats_handle(&store, &toks);
            continue;
        }
        printf("ERR CMD\n");
    }
    hist_free(&hist);
    store_free(&store);
    return 0;
}
