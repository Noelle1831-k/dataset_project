#include "app.h"

static int execute_line(char *line, Store *store, History *history) {
    char *tokens[TOKEN_MAX];
    int count = split_tokens(line, tokens, TOKEN_MAX);
    if (count == 0) {
        return 1;
    }
    const char *command = tokens[0];
    char *args[TOKEN_MAX];
    int argc = 0;
    while (argc + 1 < count) {
        args[argc] = tokens[argc + 1];
        argc += 1;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (argc != 0) {
            printf("ERR ARGS\n");
            return 1;
        }
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        analytics_stats(store, argc, args);
        return 1;
    }
    if (strcmp(command, "LIST") == 0) {
        query_list(store, argc, args);
        return 1;
    }
    if (strcmp(command, "RANK") == 0) {
        ranking_rank(store, argc, args);
        return 1;
    }
    char output[192];
    if (mutations_dispatch(store, history, command, argc, args, output,
                           sizeof(output))) {
        printf("%s\n", output);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
    return 1;
}

int main(void) {
    static Store store;
    static History history;
    char line[4096];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' ||
                              line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        if (!execute_line(line, &store, &history)) {
            break;
        }
    }
    return 0;
}
