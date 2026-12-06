#include "app.h"

static Game game;

static void dispatch(char **tokens, int argc) {
    if (strcmp(tokens[0], "INIT") == 0) {
        command_init(&game, tokens, argc);
        return;
    }
    if (strcmp(tokens[0], "ADD") == 0) {
        command_add(&game, tokens, argc);
        return;
    }
    if (strcmp(tokens[0], "LINK") == 0) {
        command_link(&game, tokens, argc);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        history_undo(&game, argc);
        return;
    }
    if (strcmp(tokens[0], "QUERY") == 0) {
        command_query(&game, tokens, argc);
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        command_rank(&game, tokens, argc);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        command_stats(&game, tokens, argc);
        return;
    }
    print_error("UNKNOWN");
}

int main(void) {
    char line[512];
    char *tokens[MAX_TOKENS];
    int argc = 0;
    game_init_empty(&game);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        argc = split_tokens(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        to_upper_text(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(tokens, argc);
    }
    return 0;
}
