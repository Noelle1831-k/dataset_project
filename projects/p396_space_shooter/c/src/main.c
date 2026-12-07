#include "app.h"

static bool is_control_command(const char *cmd) {
    if (strcmp(cmd, "SPAWN") == 0) {
        return true;
    }
    if (strcmp(cmd, "MOVE") == 0) {
        return true;
    }
    if (strcmp(cmd, "FIRE") == 0) {
        return true;
    }
    if (strcmp(cmd, "UPGRADE") == 0) {
        return true;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        return true;
    }
    if (strcmp(cmd, "LIST") == 0) {
        return true;
    }
    if (strcmp(cmd, "RANK") == 0) {
        return true;
    }
    if (strcmp(cmd, "STATS") == 0) {
        return true;
    }
    return strcmp(cmd, "STATE") == 0;
}

void dispatch(Game *game, History *history, const Tokens *tokens) {
    const char *cmd = tokens->items[0];
    if (strcmp(cmd, "INIT") == 0) {
        handle_init(game, history, tokens);
        return;
    }
    if (!game->initialized && is_control_command(cmd)) {
        print_err("STATE");
        return;
    }
    if (strcmp(cmd, "SPAWN") == 0) {
        handle_spawn(game, history, tokens);
        return;
    }
    if (strcmp(cmd, "MOVE") == 0) {
        handle_move(game, history, tokens);
        return;
    }
    if (strcmp(cmd, "FIRE") == 0) {
        handle_fire(game, history, tokens);
        return;
    }
    if (strcmp(cmd, "UPGRADE") == 0) {
        handle_upgrade(game, history, tokens);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(game, history, tokens);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        handle_list(game, tokens);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        handle_rank(game, tokens);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        handle_stats(game, tokens);
        return;
    }
    if (strcmp(cmd, "STATE") == 0) {
        handle_state(game, history, tokens);
        return;
    }
    print_err("CMD");
}

static size_t trim_line(char *line) {
    size_t begin = 0;
    size_t end = strlen(line);
    while (begin < end && isspace((unsigned char)line[begin])) {
        begin += 1;
    }
    while (end > begin && isspace((unsigned char)line[end - 1])) {
        end -= 1;
    }
    size_t length = end - begin;
    if (begin > 0 && length > 0) {
        memmove(line, line + begin, length);
    }
    line[length] = '\0';
    return length;
}

int main(void) {
    Game game;
    game_init_empty(&game);
    History *history = calloc(1, sizeof(History));
    if (history == NULL) {
        return 0;
    }
    history_clear(history);
    char raw[4096];
    while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
        if (trim_line(raw) == 0) {
            continue;
        }
        Tokens tokens;
        split_tokens(raw, &tokens);
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            if (tokens.overflow || tokens.count != 1) {
                print_err("ARGS");
                continue;
            }
            break;
        }
        dispatch(&game, history, &tokens);
    }
    free(history);
    return 0;
}
