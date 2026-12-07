#include "app.h"

void dispatch(Store *store, History *history, char **tokens, int token_count,
              char *out, size_t out_size) {
    const char *command = tokens[0];
    if (strcmp(command, "RESET") == 0) {
        command_reset(store, history, tokens, token_count, out, out_size);
        return;
    }
    if (strcmp(command, "PLACE") == 0) {
        command_place(store, history, tokens, token_count, out, out_size);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        command_remove(store, history, tokens, token_count, out, out_size);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!store_has_canvas(store)) {
            snprintf(out, out_size, "ERR NO_CANVAS");
            return;
        }
        if (token_count != 1) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        history_undo(store, history, out, out_size);
        return;
    }
    if (strcmp(command, "SHOW") == 0) {
        command_show(store, tokens, token_count, out, out_size);
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        command_top(store, tokens, token_count, out, out_size);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (!store_has_canvas(store)) {
            snprintf(out, out_size, "ERR NO_CANVAS");
            return;
        }
        if (token_count != 1) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        command_stats(store, out, out_size);
        return;
    }
    snprintf(out, out_size, "ERR UNKNOWN_COMMAND");
}

int main(void) {
    Store store;
    History history;
    char line[4096];
    char output[65536];
    char *tokens[TOKEN_LIMIT];
    memset(&store, 0, sizeof(store));
    memset(&history, 0, sizeof(history));
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int token_count = tokenize_line(line, tokens, TOKEN_LIMIT);
        if (token_count == 0) {
            continue;
        }
        if (token_count == 1 &&
            (strcmp(tokens[0], "QUIT") == 0 ||
             strcmp(tokens[0], "EOF") == 0)) {
            break;
        }
        output[0] = '\0';
        dispatch(&store, &history, tokens, token_count, output,
                 sizeof(output));
        if (output[0] != '\0') {
            fputs(output, stdout);
            fputc('\n', stdout);
        }
    }
    return 0;
}
