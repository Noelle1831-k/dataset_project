#include "app.h"

static bool command_is(const char *text, const char *upper) {
    size_t index = 0;
    while (upper[index] != '\0') {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        if (ch != upper[index]) {
            return false;
        }
        index += 1;
    }
    return text[index] == '\0';
}

static void dispatch(State *store, History *history, const Tokens *tokens) {
    const char *command = tokens->items[0];
    if (command_is(command, "ADD")) {
        add_asset(store, history, tokens);
        return;
    }
    if (command_is(command, "UPDATE")) {
        update_asset(store, history, tokens);
        return;
    }
    if (command_is(command, "DELETE")) {
        delete_asset(store, history, tokens);
        return;
    }
    if (command_is(command, "UNDO")) {
        undo_commands(store, history, tokens);
        return;
    }
    if (command_is(command, "QUERY")) {
        query_assets(store, tokens);
        return;
    }
    if (command_is(command, "RANK")) {
        rank_assets(store, tokens);
        return;
    }
    if (command_is(command, "STATS")) {
        stats_command(store, tokens);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    State store;
    History history;
    store_init(&store);
    if (!history_init(&history)) {
        return 0;
    }
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (command_is(tokens.items[0], "QUIT")) {
            break;
        }
        dispatch(&store, &history, &tokens);
    }
    history_free(&history);
    return 0;
}
