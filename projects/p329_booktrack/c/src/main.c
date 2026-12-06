#include "app.h"

void response_init(Response *response) {
    response->lines = NULL;
    response->count = 0;
    response->capacity = 0;
    response->error = NULL;
}

void response_add(Response *response, const char *text) {
    if (response->count == response->capacity) {
        int capacity = response->capacity == 0 ? 8 : response->capacity * 2;
        char **lines = (char **)realloc(response->lines,
                                        sizeof(char *) * (size_t)capacity);
        if (lines == NULL) {
            return;
        }
        response->lines = lines;
        response->capacity = capacity;
    }
    char *copy = string_duplicate(text);
    if (copy == NULL) {
        return;
    }
    response->lines[response->count] = copy;
    response->count += 1;
}

void response_free(Response *response) {
    int index = 0;
    while (index < response->count) {
        free(response->lines[index]);
        index += 1;
    }
    free(response->lines);
    response->lines = NULL;
    response->count = 0;
    response->capacity = 0;
    response->error = NULL;
}

static void dispatch(Store *store, History *history, const Tokens *tokens,
                     Response *response) {
    const char *command = tokens->items[0];
    if (string_equals_ci(command, "ADD")) {
        command_add(store, history, tokens, response);
    } else if (string_equals_ci(command, "LOG")) {
        command_log(store, history, tokens, response);
    } else if (string_equals_ci(command, "EDIT")) {
        command_edit(store, history, tokens, response);
    } else if (string_equals_ci(command, "DEL")) {
        command_delete(store, history, tokens, response);
    } else if (string_equals_ci(command, "LIST")) {
        command_list(store, tokens, response);
    } else if (string_equals_ci(command, "STATS")) {
        command_stats(store, history, tokens, response);
    } else if (string_equals_ci(command, "UNDO")) {
        if (tokens->count != 1) {
            response->error = "ERR SYNTAX";
            return;
        }
        command_undo(store, history, response);
    } else {
        response->error = "ERR SYNTAX";
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history, 100);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (split_line(line, &tokens) != 0) {
            tokens_free(&tokens);
            continue;
        }
        if (tokens.count == 0) {
            tokens_free(&tokens);
            continue;
        }
        if (tokens.count == 1 && string_equals_ci(tokens.items[0], "QUIT")) {
            tokens_free(&tokens);
            break;
        }
        Response response;
        response_init(&response);
        dispatch(&store, &history, &tokens, &response);
        if (response.error != NULL) {
            printf("%s\n", response.error);
        } else {
            int index = 0;
            while (index < response.count) {
                printf("%s\n", response.lines[index]);
                index += 1;
            }
        }
        response_free(&response);
        tokens_free(&tokens);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
