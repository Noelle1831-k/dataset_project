#include "app.h"

static bool known_command(const char *cmd) {
    return strcmp(cmd, "INIT") == 0 || strcmp(cmd, "NODE") == 0 ||
           strcmp(cmd, "LINK") == 0 || strcmp(cmd, "UNDO") == 0 ||
           strcmp(cmd, "QUERY") == 0 || strcmp(cmd, "SCORE") == 0 ||
           strcmp(cmd, "STATS") == 0;
}

void dispatch(Store *store, char tokens[][MAX_TOKEN], int n) {
    if (n < 1) {
        return;
    }
    const char *cmd = tokens[0];
    if (strcmp(cmd, "INIT") == 0) {
        long long values[2];
        if (!parse_args(tokens, n, 1, 2, values)) {
            printf("ERR ARGS\n");
            return;
        }
        if (!dim_ok(values[0]) || !dim_ok(values[1])) {
            printf("ERR RANGE\n");
            return;
        }
        store_reset(store, (int)values[0], (int)values[1]);
        printf("OK INIT %lld %lld\n", values[0], values[1]);
        return;
    }
    if (!known_command(cmd)) {
        printf("ERR CMD\n");
        return;
    }
    if (!store->inited) {
        printf("ERR NOINIT\n");
        return;
    }
    if (strcmp(cmd, "NODE") == 0) {
        long long values[3];
        if (!parse_args(tokens, n, 1, 3, values)) {
            printf("ERR ARGS\n");
            return;
        }
        apply_node(store, values[0], values[1], values[2]);
        return;
    }
    if (strcmp(cmd, "LINK") == 0) {
        if (n < 3) {
            printf("ERR ARGS\n");
            return;
        }
        long long color = 0;
        long long count = 0;
        if (!parse_int(tokens[1], &color) || !parse_int(tokens[2], &count)) {
            printf("ERR ARGS\n");
            return;
        }
        if (count < 0 || count > 200000) {
            printf("ERR ARGS\n");
            return;
        }
        Coord coords[512];
        int got = 0;
        int need = (int)(count * 2);
        if (!parse_path(tokens, n, 3, need, coords, &got)) {
            printf("ERR ARGS\n");
            return;
        }
        apply_link(store, color, coords, got);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (n != 1) {
            printf("ERR ARGS\n");
            return;
        }
        char line[128];
        if (!history_undo(store, line, sizeof(line))) {
            printf("ERR EMPTY\n");
            return;
        }
        printf("%s\n", line);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        handle_query(store, tokens, n);
        return;
    }
    if (strcmp(cmd, "SCORE") == 0) {
        if (n != 1) {
            printf("ERR ARGS\n");
            return;
        }
        printf("SCORE %d\n", compute_score(store));
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (n != 1) {
            printf("ERR ARGS\n");
            return;
        }
        char line[256];
        format_stats(store, line, sizeof(line));
        printf("%s\n", line);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store store;
    store_init(&store);
    char line[8192];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int n = tokenize(line, tokens, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, tokens, n);
    }
    return 0;
}
