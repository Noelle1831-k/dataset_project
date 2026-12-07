#include "app.h"

static void handle_undo(Store *store, History *history, char **tokens, int count) {
    if (count != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    long long number = 0;
    if (!parse_int(tokens[1], &number)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (number < 1 || number > 100000) {
        printf("ERR RANGE\n");
        return;
    }
    int actual = history_undo(history, store, (int)number);
    printf("UNDONE %d\n", actual);
}

static void dispatch(Store *store, History *history, char **tokens, int count) {
    const char *command = tokens[0];
    if (strcmp(command, "QUERY") == 0) {
        query_execute(store, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, history, tokens, count);
    } else {
        mutate_execute(store, history, tokens, count);
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = tokenize_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    store_clear(&store);
    history_clear(&history);
    return 0;
}
