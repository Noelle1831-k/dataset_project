#include "app.h"

static void dispatch_command(Store *store, History *history, char **tokens, int count) {
    char command[32];
    uppercase_command(tokens[0], command, sizeof(command));
    if (strcmp(command, "ADD") == 0) {
        if (!arity_ok(count, 4)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_id(tokens[1])) {
            printf("ERR ID\n");
            return;
        }
        if (!valid_metric(tokens[2])) {
            printf("ERR METRIC\n");
            return;
        }
        long long value = 0;
        if (!parse_integer(tokens[3], &value, MIN_VALUE, MAX_VALUE)) {
            printf("ERR VALUE\n");
            return;
        }
        char metric[MAX_METRIC_LEN + 1];
        normalize_metric(tokens[2], metric, sizeof(metric));
        cmd_add(store, history, tokens[1], metric, value);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (!arity_ok(count, 3)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_id(tokens[1])) {
            printf("ERR ID\n");
            return;
        }
        long long value = 0;
        if (!parse_integer(tokens[2], &value, MIN_VALUE, MAX_VALUE)) {
            printf("ERR VALUE\n");
            return;
        }
        cmd_update(store, history, tokens[1], value);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        if (!arity_ok(count, 2)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_id(tokens[1])) {
            printf("ERR ID\n");
            return;
        }
        cmd_delete(store, history, tokens[1]);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!arity_ok(count, 1)) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_undo(store, history);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        if (!arity_ok(count, 2)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_metric(tokens[1])) {
            printf("ERR METRIC\n");
            return;
        }
        char metric[MAX_METRIC_LEN + 1];
        normalize_metric(tokens[1], metric, sizeof(metric));
        cmd_list(store, metric);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (!arity_ok(count, 2)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_metric(tokens[1])) {
            printf("ERR METRIC\n");
            return;
        }
        char metric[MAX_METRIC_LEN + 1];
        normalize_metric(tokens[1], metric, sizeof(metric));
        cmd_stats(store, metric);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        if (!arity_ok(count, 3)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_metric(tokens[1])) {
            printf("ERR METRIC\n");
            return;
        }
        long long limit = 0;
        if (!parse_integer(tokens[2], &limit, 0, 1000)) {
            printf("ERR ARG\n");
            return;
        }
        char metric[MAX_METRIC_LEN + 1];
        normalize_metric(tokens[1], metric, sizeof(metric));
        cmd_rank(store, metric, limit);
        return;
    }
    if (strcmp(command, "OUTLIERS") == 0) {
        if (!arity_ok(count, 3)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_metric(tokens[1])) {
            printf("ERR METRIC\n");
            return;
        }
        long long factor = 0;
        if (!parse_integer(tokens[2], &factor, 0, 100)) {
            printf("ERR ARG\n");
            return;
        }
        char metric[MAX_METRIC_LEN + 1];
        normalize_metric(tokens[1], metric, sizeof(metric));
        cmd_outliers(store, metric, factor);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (!arity_ok(count, 1)) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_report(store);
        return;
    }
    printf("ERR COMMAND\n");
}

int main(void) {
    Store store;
    History history;
    store.count = 0;
    history.count = 0;
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length--;
        }
        char *tokens[MAX_TOKENS];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[32];
        uppercase_command(tokens[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch_command(&store, &history, tokens, count);
    }
    return 0;
}
