#include "app.h"

void command_init(Game *game, char **tokens, int argc) {
    int values[2];
    if (!has_args(argc, 2)) {
        print_error("ARGS");
        return;
    }
    if (!parse_numbers(tokens, 2, values)) {
        print_error("ARG");
        return;
    }
    if (values[0] < 1 || values[0] > 10 || values[1] < 1 || values[1] > 10) {
        print_error("RANGE");
        return;
    }
    game_reset(game, values[0], values[1]);
    printf("OK INIT %d %d\n", values[0], values[1]);
}

void command_add(Game *game, char **tokens, int argc) {
    int values[3];
    if (!has_args(argc, 3)) {
        print_error("ARGS");
        return;
    }
    if (!parse_numbers(tokens, 3, values)) {
        print_error("ARG");
        return;
    }
    if (!game->initialized) {
        print_error("NOSTATE");
        return;
    }
    if (values[0] < 1 || values[0] > game->rows || values[1] < 1 || values[1] > game->cols) {
        print_error("RANGE");
        return;
    }
    if (!is_color(values[2])) {
        print_error("COLOR");
        return;
    }
    if (game_get(game, values[0] - 1, values[1] - 1) != 0) {
        print_error("OCCUPIED");
        return;
    }
    history_record(game);
    game_set(game, values[0] - 1, values[1] - 1, values[2]);
    game->adds += 1;
    printf("OK ADD %d %d %d\n", values[0], values[1], values[2]);
}

int shortest_path(const Game *game, int r1, int c1, int r2, int c2) {
    int distance[MAX_SIZE][MAX_SIZE];
    int queue_r[MAX_CELLS];
    int queue_c[MAX_CELLS];
    int head = 0;
    int tail = 0;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int row = 0;
    int col = 0;
    int i = 0;
    for (row = 0; row < MAX_SIZE; row += 1) {
        for (col = 0; col < MAX_SIZE; col += 1) {
            distance[row][col] = -1;
        }
    }
    distance[r1][c1] = 0;
    queue_r[tail] = r1;
    queue_c[tail] = c1;
    tail += 1;
    while (head < tail) {
        int current_r = queue_r[head];
        int current_c = queue_c[head];
        head += 1;
        if (current_r == r2 && current_c == c2) {
            return distance[current_r][current_c];
        }
        for (i = 0; i < 4; i += 1) {
            int next_r = current_r + dr[i];
            int next_c = current_c + dc[i];
            if (!game_inside(game, next_r, next_c)) {
                continue;
            }
            if (distance[next_r][next_c] != -1) {
                continue;
            }
            if (game->board[next_r][next_c] != 0 && !(next_r == r2 && next_c == c2)) {
                continue;
            }
            distance[next_r][next_c] = distance[current_r][current_c] + 1;
            queue_r[tail] = next_r;
            queue_c[tail] = next_c;
            tail += 1;
        }
    }
    return 0;
}

void command_link(Game *game, char **tokens, int argc) {
    int values[4];
    int steps = 0;
    int gain = 0;
    int color = 0;
    if (!has_args(argc, 4)) {
        print_error("ARGS");
        return;
    }
    if (!parse_numbers(tokens, 4, values)) {
        print_error("ARG");
        return;
    }
    if (!game->initialized) {
        print_error("NOSTATE");
        return;
    }
    if (values[0] < 1 || values[0] > game->rows || values[1] < 1 || values[1] > game->cols) {
        print_error("RANGE");
        return;
    }
    if (values[2] < 1 || values[2] > game->rows || values[3] < 1 || values[3] > game->cols) {
        print_error("RANGE");
        return;
    }
    if (values[0] == values[2] && values[1] == values[3]) {
        print_error("SAME");
        return;
    }
    color = game_get(game, values[0] - 1, values[1] - 1);
    if (color == 0 || game_get(game, values[2] - 1, values[3] - 1) == 0) {
        print_error("EMPTY");
        return;
    }
    if (color != game_get(game, values[2] - 1, values[3] - 1)) {
        print_error("COLOR");
        return;
    }
    steps = shortest_path(game, values[0] - 1, values[1] - 1, values[2] - 1, values[3] - 1);
    if (steps == 0) {
        print_error("NO_PATH");
        return;
    }
    history_record(game);
    gain = 100 + 5 * color + 10 * (steps - 1);
    game->score += gain;
    game->moves += 1;
    game->links += 1;
    game_set(game, values[0] - 1, values[1] - 1, 0);
    game_set(game, values[2] - 1, values[3] - 1, 0);
    printf("OK LINK %d %d %d %d %d %d %d %d\n", values[0], values[1], values[2],
        values[3], color, steps, gain, game->score);
}
