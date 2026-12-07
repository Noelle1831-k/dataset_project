#include "app.h"

int handle_line(Store *store, const char *line) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int ntok = split_line(line, tokens, MAX_TOKENS);
    if (ntok == 0) {
        return 1;
    }
    const char *command = tokens[0];
    if (strcmp(command, "QUIT") == 0) {
        return 0;
    }
    if (strcmp(command, "INIT") == 0) {
        if (ntok != 1) {
            printf("ERR BAD_ARGS\n");
        } else {
            store_reset(store);
            history_reset();
            printf("OK INIT\n");
        }
    } else if (strcmp(command, "ADD") == 0) {
        cmd_add(store, tokens, ntok);
    } else if (strcmp(command, "UPDATE") == 0) {
        cmd_update(store, tokens, ntok);
    } else if (strcmp(command, "DELETE") == 0) {
        cmd_delete(store, tokens, ntok);
    } else if (strcmp(command, "RATE") == 0) {
        cmd_rate(store, tokens, ntok);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, tokens, ntok);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, tokens, ntok);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, tokens, ntok);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
    return 1;
}

int run_app(void) {
    Store store;
    store_init(&store);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int keepGoing = handle_line(&store, line);
        if (!keepGoing) {
            break;
        }
    }
    store_reset(&store);
    history_reset();
    return 0;
}

int main(void) {
    return run_app();
}
