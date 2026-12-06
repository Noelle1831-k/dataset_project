#include "app.h"

static const char *status_name(const Game *game) {
    if (!game->active) {
        return "IDLE";
    }
    return game->completed ? "COMPLETE" : "ACTIVE";
}

static void undo_line(Game *game, char *output, size_t size) {
    if (!history_undo(game)) {
        snprintf(output, size, "ERR UNDO_EMPTY");
        return;
    }
    snprintf(output, size, "OK UNDO level=%d row=%d col=%d ticks=%d moves=%d status=%s",
             game->level, game->row, game->col, game->ticks, game->moves,
             status_name(game));
}

static void dispatch(Game *game, const char *name, char tokens[][TOKEN_LEN], int count) {
    char output[MAP_LINE_LEN];
    char lines[MAP_CAPACITY + MAX_RANK][MAP_LINE_LEN];
    int produced = 0;
    if (strcmp(name, "INIT") == 0) {
        start_level(game, tokens[1], output, sizeof(output));
        printf("%s\n", output);
    } else if (strcmp(name, "MOVE") == 0) {
        move_player(game, tokens[1], output, sizeof(output));
        printf("%s\n", output);
    } else if (strcmp(name, "UNDO") == 0) {
        undo_line(game, output, sizeof(output));
        printf("%s\n", output);
    } else if (strcmp(name, "STATE") == 0) {
        state_line(game, output, sizeof(output));
        printf("%s\n", output);
    } else if (strcmp(name, "MAP") == 0) {
        produced = map_region(game, tokens, count, lines, MAP_CAPACITY);
    } else if (strcmp(name, "RANK") == 0) {
        produced = rank_lines(game, tokens[1], lines,
                              MAP_CAPACITY + MAX_RANK);
    } else if (strcmp(name, "STATS") == 0) {
        stats_line(game, output, sizeof(output));
        printf("%s\n", output);
    }
    int index = 0;
    while (index < produced) {
        printf("%s\n", lines[index]);
        index += 1;
    }
}

int main(void) {
    Game game;
    init_game(&game);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[TOKEN_CAPACITY][TOKEN_LEN];
        int count = split_line(line, tokens, TOKEN_CAPACITY);
        if (count == 0) {
            continue;
        }
        char name[TOKEN_LEN];
        char error[16];
        parse_command(tokens, count, name, error);
        if (error[0] != '\0') {
            printf("ERR %s\n", error);
            continue;
        }
        if (strcmp(name, "QUIT") == 0) {
            break;
        }
        dispatch(&game, name, tokens, count);
    }
    return 0;
}
