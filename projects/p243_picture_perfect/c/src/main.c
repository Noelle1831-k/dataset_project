#include "app.h"

void dispatch_command(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        cmd_init(store, argc, tokens);
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, argc, tokens);
        return;
    }
    if (strcmp(command, "PLACE") == 0) {
        cmd_place(store, argc, tokens);
        return;
    }
    if (strcmp(command, "TURN") == 0) {
        cmd_turn(store, argc, tokens);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        cmd_remove(store, argc, tokens);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, argc, tokens);
        return;
    }
    if (strcmp(command, "FIT") == 0) {
        cmd_fit(store, argc, tokens);
        return;
    }
    if (strcmp(command, "EVAL") == 0) {
        cmd_eval(store, argc, tokens);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        cmd_list(store, argc, tokens);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, argc, tokens);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, argc, tokens);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, argc, tokens);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    static Store store;
    char line[1024];
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int argc = 0;
    store_reset(&store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!split_line(line, tokens, &argc)) {
            printf("ERR ARGS\n");
            continue;
        }
        if (argc == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch_command(&store, argc, tokens);
    }
    return 0;
}
