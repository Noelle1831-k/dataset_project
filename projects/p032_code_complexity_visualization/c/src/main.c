#include "app.h"

static void dispatch(App *state, char tokens[][TOKEN_SIZE], int count) {
    if (same_ci(tokens[0], "ADD")) {
        puts(add_component(state, tokens, count));
    } else if (same_ci(tokens[0], "UPDATE")) {
        puts(update_component(state, tokens, count));
    } else if (same_ci(tokens[0], "DELETE")) {
        puts(delete_component(state, tokens, count));
    } else if (same_ci(tokens[0], "UNDO")) {
        if (count != 1) {
            puts("ERR SYNTAX");
        } else {
            puts(undo_command(state));
        }
    } else if (same_ci(tokens[0], "SHOW")) {
        show_command(state, tokens, count);
    } else if (same_ci(tokens[0], "TOP")) {
        top_command(state, tokens, count);
    } else if (same_ci(tokens[0], "STATS")) {
        stats_command(state, tokens, count);
    } else {
        puts("ERR SYNTAX");
    }
}

int main(void) {
    static App state;
    char line[2048];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    store_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (same_ci(tokens[0], "QUIT")) {
            break;
        }
        dispatch(&state, tokens, count);
    }
    return 0;
}
