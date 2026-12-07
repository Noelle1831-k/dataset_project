#include "app.h"

void dispatch(Store *store, History *hist, int ntok, char **tokens) {
    const char *cmd = tokens[0];
    int argc = ntok - 1;
    if (strcmp(cmd, "OPEN") == 0) {
        long long target = 0;
        if (argc != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_id(tokens[1]) || !valid_name(tokens[2])) {
            printf("ERR ARGS\n");
            return;
        }
        if (!parse_int(tokens[3], &target) || target < 0
            || target > MONEY_LIMIT) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_open(store, hist, tokens[1], tokens[2], target);
        return;
    }
    if (strcmp(cmd, "DEPOSIT") == 0 || strcmp(cmd, "WITHDRAW") == 0) {
        long long amount = 0;
        if (argc != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_id(tokens[1])) {
            printf("ERR ARGS\n");
            return;
        }
        if (!parse_positive(tokens[2], &amount) || amount > MONEY_LIMIT) {
            printf("ERR ARGS\n");
            return;
        }
        if (strcmp(cmd, "DEPOSIT") == 0) {
            cmd_deposit(store, hist, tokens[1], amount);
        } else {
            cmd_withdraw(store, hist, tokens[1], amount);
        }
        return;
    }
    if (strcmp(cmd, "SETGOAL") == 0) {
        long long target = 0;
        if (argc != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_id(tokens[1])) {
            printf("ERR ARGS\n");
            return;
        }
        if (!parse_int(tokens[2], &target) || target < 0
            || target > MONEY_LIMIT) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_setgoal(store, hist, tokens[1], target);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_undo(store, hist);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        long long limit = 0;
        if (argc != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_positive(tokens[1], &limit)) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_top(store, limit);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        const char *prefix = NULL;
        if (argc != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        prefix = tokens[1];
        if (strcmp(prefix, "-") != 0 && !valid_id(prefix)) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_query(store, prefix);
        return;
    }
    if (strcmp(cmd, "REPORT") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_report(store);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (argc != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_stats(store);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Store store;
    History hist;
    char line[LINE_CAP];
    store_init(&store);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        dispatch(&store, &hist, ntok, tokens);
    }
    return 0;
}
