#include "app.h"

static void handle_task(char **tokens, int count, Store *store,
                        History *history) {
    char result[128];
    if (count < 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(tokens[1], "ADD") == 0) {
        AddValues values;
        if (!parse_add(tokens + 2, count - 2, &values)) {
            printf("ERR ARG\n");
            return;
        }
        task_add(store, history, &values, result, sizeof(result));
    } else if (strcmp(tokens[1], "UPDATE") == 0) {
        UpdateValues values;
        if (!parse_update(tokens + 2, count - 2, &values)) {
            printf("ERR ARG\n");
            return;
        }
        task_update(store, history, &values, result, sizeof(result));
    } else if (strcmp(tokens[1], "DEL") == 0) {
        long long ident = 0;
        if (count != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_long(tokens[2], 1, 1000000000LL, &ident)) {
            printf("ERR ARG\n");
            return;
        }
        task_delete(store, history, ident, result, sizeof(result));
    } else {
        printf("ERR SYNTAX\n");
        return;
    }
    printf("%s\n", result);
}

static void handle_query(char **tokens, int count, Store *store) {
    long long begin = 0;
    long long end = 0;
    long long minimum = 0;
    bool has_minimum = count == 4;
    if (count != 3 && count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_window(tokens + 1, 2, &begin, &end)) {
        printf("ERR ARG\n");
        return;
    }
    if (has_minimum && !parse_long(tokens[3], 1, 5, &minimum)) {
        printf("ERR ARG\n");
        return;
    }
    query_print(store, stdout, begin, end, (int)minimum, has_minimum);
}

static void handle_command(char **tokens, int count, Store *store,
                           History *history) {
    if (strcmp(tokens[0], "TASK") == 0) {
        handle_task(tokens, count, store, history);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        char result[128];
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        task_rollback(store, history, result, sizeof(result));
        printf("%s\n", result);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        handle_query(tokens, count, store);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        long long limit = 0;
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_long(tokens[1], 0, 1000000000LL, &limit)) {
            printf("ERR ARG\n");
            return;
        }
        ranking_print(store, stdout, limit);
    } else if (strcmp(tokens[0], "REPORT") == 0) {
        long long begin = 0;
        long long end = 0;
        if (count != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_window(tokens + 1, 2, &begin, &end)) {
            printf("ERR ARG\n");
            return;
        }
        report_print(store, stdout, begin, end);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Store store;
    History history;
    char line[8192];
    char *tokens[32];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, 32);
        if (count <= 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        handle_command(tokens, count, &store, &history);
    }
    return 0;
}
