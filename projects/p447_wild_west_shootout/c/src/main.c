#include "app.h"

static void do_init(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out) {
    int capacity = 0;
    char mode[8];
    if (count != 3) {
        snprintf(out, OUT_SIZE, "ERR ARGS");
        return;
    }
    if (!parse_bounded(tokens[1], 1, 64, &capacity) || !parse_mode(tokens[2], mode)) {
        snprintf(out, OUT_SIZE, "ERR DOMAIN");
        return;
    }
    game_init(game, capacity, mode);
    history_clear(history);
    snprintf(out, OUT_SIZE, "OK INIT %d %s", capacity, mode);
}

static void do_rank(Game *game, char tokens[][MAX_TOKEN], int count, char *out) {
    int limit = 0;
    char role[12];
    role[0] = '\0';
    if (!game->active) {
        snprintf(out, OUT_SIZE, "ERR NO_INIT");
        return;
    }
    if (count != 2 && count != 3) {
        snprintf(out, OUT_SIZE, "ERR ARGS");
        return;
    }
    if (!parse_bounded(tokens[1], 1, 64, &limit)) {
        snprintf(out, OUT_SIZE, "ERR DOMAIN");
        return;
    }
    if (count == 3 && !parse_role(tokens[2], role)) {
        snprintf(out, OUT_SIZE, "ERR DOMAIN");
        return;
    }
    rank_render(game, limit, role, out, OUT_SIZE);
}

static void dispatch(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out) {
    if (strcmp(tokens[0], "INIT") == 0) {
        do_init(game, history, tokens, count, out);
    } else if (strcmp(tokens[0], "ADD") == 0) {
        cmd_add(game, history, tokens, count, out);
    } else if (strcmp(tokens[0], "TRAIN") == 0) {
        cmd_train(game, history, tokens, count, out);
    } else if (strcmp(tokens[0], "SHOOT") == 0) {
        cmd_shoot(game, history, tokens, count, out);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        if (!game->active) {
            snprintf(out, OUT_SIZE, "ERR NO_INIT");
        } else if (count != 1) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            char label[16];
            if (history_undo(history, game, label, 16)) {
                snprintf(out, OUT_SIZE, "OK UNDO %s", label);
            } else {
                snprintf(out, OUT_SIZE, "ERR UNDO_EMPTY");
            }
        }
    } else if (strcmp(tokens[0], "RANK") == 0) {
        do_rank(game, tokens, count, out);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        if (!game->active) {
            snprintf(out, OUT_SIZE, "ERR NO_INIT");
        } else if (count != 1) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            analytics_stats(game, out, OUT_SIZE);
        }
    } else {
        snprintf(out, OUT_SIZE, "ERR UNKNOWN");
    }
}

int main(void) {
    Game game;
    History history;
    char line[MAX_LINE];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char out[OUT_SIZE];
    game_init(&game, 0, "");
    history_clear(&history);
    while (fgets(line, MAX_LINE, stdin) != NULL) {
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&game, &history, tokens, count, out);
        printf("%s\n", out);
    }
    return 0;
}
