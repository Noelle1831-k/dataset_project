#include "app.h"

static void handle(Game *game, History *history, const char *line, char *out) {
    Tokens tokens;
    split_line(line, &tokens);
    if (tokens.count == 0) {
        out_clear(out);
        return;
    }
    const char *verb = tokens.items[0];
    Tokens args;
    args.count = tokens.count - 1;
    for (int i = 1; i < tokens.count; i += 1) {
        memcpy(args.items[i - 1], tokens.items[i], MAX_TOKEN_LEN);
    }
    if (strcmp(verb, "QUIT") == 0) {
        out_clear(out);
        out_append(out, "QUIT");
        return;
    }
    if (strcmp(verb, "INIT") == 0) {
        cmd_init(game, history, &args, out);
        return;
    }
    if (!game->inited) {
        out_clear(out);
        out_append(out, "ERR STATE");
        return;
    }
    if (strcmp(verb, "SET") == 0) {
        cmd_set(game, &args, out);
        return;
    }
    if (strcmp(verb, "MOVE") == 0) {
        cmd_move(game, history, &args, out);
        return;
    }
    if (strcmp(verb, "NEXT") == 0) {
        cmd_next(game, history, &args, out);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        out_clear(out);
        if (args.count != 0) {
            out_append(out, "ERR ARGS");
            return;
        }
        if (!history_undo(history, game, out)) {
            out_clear(out);
            out_append(out, "ERR STATE");
        }
        return;
    }
    if (strcmp(verb, "STATE") == 0) {
        cmd_state(game, &args, out);
        return;
    }
    if (strcmp(verb, "PATH") == 0) {
        cmd_path(game, &args, out);
        return;
    }
    if (strcmp(verb, "NEAREST") == 0) {
        cmd_nearest(game, &args, out);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        cmd_stats(game, &args, out);
        return;
    }
    out_clear(out);
    out_append(out, "ERR UNKNOWN");
}

int main(void) {
    Game game;
    History history;
    game_init(&game);
    history_init(&history);
    char line[4096];
    char out[OUT_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        handle(&game, &history, line, out);
        if (strcmp(out, "QUIT") == 0) {
            break;
        }
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    history_free(&history);
    game_free(&game);
    return 0;
}
