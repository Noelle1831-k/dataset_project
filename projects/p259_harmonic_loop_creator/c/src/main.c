#include "app.h"

void dispatch(Store *store, const char *line) {
    char tokens[TOKEN_SLOTS][TOKEN_MAX];
    int count = split_tokens(line, tokens, TOKEN_SLOTS);
    if (count == 0) {
        return;
    }
    const char *command = tokens[0];
    if (token_equals(command, "TEMPO")) {
        cmd_tempo(store, tokens, count);
    } else if (token_equals(command, "ADD")) {
        cmd_add(store, tokens, count);
    } else if (token_equals(command, "SET")) {
        cmd_set(store, tokens, count);
    } else if (token_equals(command, "DEL")) {
        cmd_del(store, tokens, count);
    } else if (token_equals(command, "MOVE")) {
        cmd_move(store, tokens, count);
    } else if (token_equals(command, "TRANSPOSE")) {
        cmd_transpose(store, tokens, count);
    } else if (token_equals(command, "UNDO")) {
        cmd_undo(store, tokens, count);
    } else if (token_equals(command, "LIST")) {
        cmd_list(store, tokens, count);
    } else if (token_equals(command, "RANK")) {
        cmd_rank(store, tokens, count);
    } else if (token_equals(command, "STATS")) {
        cmd_stats(store, tokens, count);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Store store;
    store.bpm = 120;
    store.shift = 0;
    store.count = 0;
    store.hist_count = 0;
    char buffer[512];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t length = strlen(buffer);
        while (length > 0 && (buffer[length - 1] == '\n' || buffer[length - 1] == '\r')) {
            length -= 1;
            buffer[length] = '\0';
        }
        if (is_blank_line(buffer)) {
            continue;
        }
        char tokens[TOKEN_SLOTS][TOKEN_MAX];
        split_tokens(buffer, tokens, TOKEN_SLOTS);
        if (token_equals(tokens[0], "QUIT")) {
            break;
        }
        dispatch(&store, buffer);
    }
    return 0;
}
