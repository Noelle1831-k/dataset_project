#include "app.h"

static bool execute_line(Store *store, History *history, const char *line) {
    Token tokens[MAX_TOKENS];
    int count = tokenize_line(line, tokens, MAX_TOKENS);
    if (count <= 0) {
        return false;
    }
    const char *command = tokens[0];
    Token *args = tokens + 1;
    int argc = count - 1;
    if (strcmp(command, "QUIT") == 0) {
        if (argc == 0) {
            return true;
        }
        printf("ERR ARG\n");
    } else if (strcmp(command, "ADD") == 0) {
        cmd_add(store, history, args, argc);
    } else if (strcmp(command, "UPDATE") == 0) {
        cmd_update(store, history, args, argc);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_delete(store, history, args, argc);
    } else if (strcmp(command, "LIST") == 0) {
        cmd_list(store, args, argc);
    } else if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, args, argc);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, args, argc);
    } else if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            printf("ERR ARG\n");
        } else {
            const char *label = NULL;
            if (undo_last(history, store, &label)) {
                printf("OK UNDO %s\n", label);
            } else {
                printf("ERR EMPTY\n");
            }
        }
    } else {
        printf("ERR CMD\n");
    }
    return false;
}

int run_protocol(void) {
    static Store store;
    static History history;
    store_init(&store);
    history.size = 0;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (execute_line(&store, &history, line)) {
            return 0;
        }
    }
    return 0;
}

int main(void) {
    return run_protocol();
}
