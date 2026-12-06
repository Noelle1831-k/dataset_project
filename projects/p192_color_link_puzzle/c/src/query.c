#include "app.h"

void command_query(Game *game, char **tokens, int argc) {
    int row = 0;
    int col = 0;
    int value = 0;
    if (!game->initialized) {
        print_error("NOSTATE");
        return;
    }
    if (argc < 2) {
        print_error("ARGS");
        return;
    }
    to_upper_text(tokens[1]);
    if (strcmp(tokens[1], "CELL") == 0) {
        if (argc != 4) {
            print_error("ARGS");
            return;
        }
        if (!parse_int_token(tokens[2], &row) || !parse_int_token(tokens[3], &col)) {
            print_error("ARG");
            return;
        }
        if (row < 1 || row > game->rows || col < 1 || col > game->cols) {
            print_error("RANGE");
            return;
        }
        value = game_get(game, row - 1, col - 1);
        if (value == 0) {
            printf("CELL %d %d .\n", row, col);
        } else {
            printf("CELL %d %d %d\n", row, col, value);
        }
        return;
    }
    if (strcmp(tokens[1], "COLOR") == 0) {
        if (argc != 3) {
            print_error("ARGS");
            return;
        }
        if (!parse_int_token(tokens[2], &value)) {
            print_error("ARG");
            return;
        }
        if (!is_color(value)) {
            print_error("COLOR");
            return;
        }
        printf("COLOR %d %d\n", value, game_color_count(game, value));
        return;
    }
    if (strcmp(tokens[1], "FREE") == 0) {
        if (argc != 2) {
            print_error("ARGS");
            return;
        }
        printf("FREE %d\n", game_empty(game));
        return;
    }
    print_error("ARGS");
}
