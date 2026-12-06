#include "app.h"

void state_line(const Game *game, char *output, size_t size) {
    if (!game->active) {
        snprintf(output, size,
                 "STATE level=0 row=0 col=0 moves=0 ticks=0 status=IDLE history=0 runs=%d",
                 game->run_count);
        return;
    }
    const char *status = game->completed ? "COMPLETE" : "ACTIVE";
    snprintf(output, size,
             "STATE level=%d row=%d col=%d moves=%d ticks=%d status=%s history=%d runs=%d",
             game->level, game->row, game->col, game->moves, game->ticks,
             status, history_depth(game), game->run_count);
}

int map_region(Game *game, char tokens[][TOKEN_LEN], int count,
               char lines[][MAP_LINE_LEN], int capacity) {
    if (!game->active) {
        snprintf(lines[0], MAP_LINE_LEN, "ERR STATE");
        return 1;
    }
    long long values[4] = {0, 0, 0, 0};
    int index = 0;
    while (index < 4) {
        if (index >= count - 1 || !parse_integer(tokens[index + 1], &values[index])) {
            snprintf(lines[0], MAP_LINE_LEN, "ERR ARG");
            return 1;
        }
        index += 1;
    }
    const Maze *maze = &game->levels[game->level - 1];
    if (values[0] < 0 || values[1] < 0 || values[2] >= maze->rows ||
        values[3] >= maze->cols) {
        snprintf(lines[0], MAP_LINE_LEN, "ERR BOUNDS");
        return 1;
    }
    if (values[0] > values[2] || values[1] > values[3]) {
        snprintf(lines[0], MAP_LINE_LEN, "ERR BOUNDS");
        return 1;
    }
    int r1 = (int)values[0];
    int c1 = (int)values[1];
    int r2 = (int)values[2];
    int c2 = (int)values[3];
    int produced = 0;
    int row = r1;
    while (row <= r2 && produced < capacity) {
        int col = c1;
        int width = 0;
        while (col <= c2 && width < MAP_LINE_LEN - 1) {
            lines[produced][width] = cell_char(game, row, col);
            width += 1;
            col += 1;
        }
        lines[produced][width] = '\0';
        produced += 1;
        row += 1;
    }
    return produced;
}
