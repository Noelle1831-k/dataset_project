#include "app.h"

static void upper_token(char *tok) {
    int i = 0;
    for (i = 0; tok[i] != '\0'; i += 1) {
        if (tok[i] >= 'a' && tok[i] <= 'z') {
            tok[i] = (char)(tok[i] - 32);
        }
    }
}

int dispatch(Store *store, History *hist,
             char tokens[MAX_TOKENS][TOKEN_LEN], int ntokens) {
    char cmd[TOKEN_LEN];
    char op[16];
    if (ntokens == 0) {
        return 0;
    }
    memcpy(cmd, tokens[0], strlen(tokens[0]) + 1);
    upper_token(cmd);
    if (strcmp(cmd, "INIT") == 0) {
        cmd_init(store, hist, tokens, ntokens);
        return 0;
    }
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(cmd, "CREATE") == 0) {
        cmd_create(store, hist, tokens, ntokens);
    } else if (strcmp(cmd, "SET") == 0) {
        cmd_set(store, hist, tokens, ntokens);
    } else if (strcmp(cmd, "EQUIP") == 0) {
        cmd_equip(store, hist, tokens, ntokens);
    } else if (strcmp(cmd, "LEVELUP") == 0) {
        cmd_levelup(store, hist, tokens, ntokens);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(store, hist, tokens, ntokens);
    } else if (strcmp(cmd, "GET") == 0) {
        cmd_get(store, tokens, ntokens);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(store, tokens, ntokens);
    } else if (strcmp(cmd, "TOP") == 0) {
        cmd_top(store, tokens, ntokens);
    } else if (strcmp(cmd, "STATS") == 0) {
        if (ntokens != 1) {
            printf("ERR ARGS\n");
        } else {
            cmd_stats(store);
        }
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (ntokens != 1) {
            printf("ERR ARGS\n");
        } else if (!hist_undo(hist, store, op, (int)sizeof(op))) {
            printf("ERR EMPTY\n");
        } else {
            printf("OK UNDO %s\n", op);
        }
    } else {
        printf("ERR UNKNOWN\n");
    }
    return 0;
}

int main(void) {
    Store store;
    History hist;
    char line[4096];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int stop = 0;
    store.points = 10;
    store.total_created = 0;
    store.total_deleted = 0;
    store.items = NULL;
    store.count = 0;
    store.cap = 0;
    hist.frames = NULL;
    hist.count = 0;
    hist.cap = 0;
    while (!stop && fgets(line, (int)sizeof(line), stdin) != NULL) {
        int ntokens = split_line(line, tokens);
        if (ntokens == 0) {
            continue;
        }
        stop = dispatch(&store, &hist, tokens, ntokens);
    }
    hist_free(&hist);
    store_free(&store);
    return 0;
}
