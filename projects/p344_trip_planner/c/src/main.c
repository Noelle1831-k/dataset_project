#include "app.h"

static void upper_command(const char *source, char *target) {
    int index = 0;
    while (source[index] != '\0' && index < TOKEN_LEN - 1) {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        target[index] = ch;
        index += 1;
    }
    target[index] = '\0';
}

static void dispatch(char (*tokens)[TOKEN_LEN], int count,
                     Store *store, History *history) {
    char command[TOKEN_LEN];
    upper_command(tokens[0], command);
    if (strcmp(command, "ADD") == 0) {
        add_route(store, history, tokens, count);
    } else if (strcmp(command, "UPDATE") == 0) {
        update_route(store, history, tokens, count);
    } else if (strcmp(command, "DEL") == 0) {
        delete_route(store, history, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            puts("ERR ARG");
        } else {
            history_undo(history, store);
        }
    } else if (strcmp(command, "LIST") == 0) {
        list_routes(store, tokens, count);
    } else if (strcmp(command, "PLAN") == 0) {
        plan_trip(store, tokens, count);
    } else if (strcmp(command, "RANK") == 0) {
        rank_routes(store, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            puts("ERR ARG");
        } else {
            stats_report(store);
        }
    } else {
        puts("ERR UNKNOWN");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history.count = 0;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[TOKEN_LEN];
        upper_command(tokens[0], command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(tokens, count, &store, &history);
    }
    return 0;
}
