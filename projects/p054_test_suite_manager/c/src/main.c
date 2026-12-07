#include "app.h"

int dispatch(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    char name[TOKEN_LEN];
    command_name(tokens[0], name);
    if (strcmp(name, "SUITE") == 0) {
        cmd_suite(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "CASE") == 0) {
        cmd_case(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "UPDATE") == 0) {
        cmd_update(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "DEL") == 0) {
        cmd_del(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "UNDO") == 0) {
        cmd_undo(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "QUERY") == 0) {
        cmd_query(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "SCHEDULE") == 0) {
        cmd_schedule(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "RANK") == 0) {
        cmd_rank(st, hist, tokens, count);
        return 0;
    }
    if (strcmp(name, "STATS") == 0) {
        cmd_stats(st, hist, tokens, count);
        return 0;
    }
    printf("ERR CMD\n");
    return -1;
}

int run(void) {
    static char line[8192];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    char name[TOKEN_LEN];
    Store store;
    History hist;
    init_store(&store);
    memset(&hist, 0, sizeof(hist));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        command_name(tokens[0], name);
        if (strcmp(name, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, count);
    }
    return 0;
}

int main(void) {
    return run();
}
