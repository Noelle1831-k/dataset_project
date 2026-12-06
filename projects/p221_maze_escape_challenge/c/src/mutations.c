#include "app.h"

void start_level(Game *game, const char *token, char *output, size_t size) {
    int level = 0;
    if (!parse_level(token, &level)) {
        snprintf(output, size, "ERR ARG");
        return;
    }
    history_clear(game);
    history_push(game);
    game->level = level;
    game->active = 1;
    game->completed = 0;
    game->row = game->levels[level - 1].start_row;
    game->col = game->levels[level - 1].start_col;
    game->ticks = 0;
    game->moves = 0;
    const Maze *maze = &game->levels[level - 1];
    snprintf(output, size,
             "OK INIT level=%d rows=%d cols=%d start=1,1 exit=%d,%d",
             level, maze->rows, maze->cols, maze->exit_row, maze->exit_col);
}

void move_player(Game *game, const char *token, char *output, size_t size) {
    char direction[TOKEN_LEN];
    if (!parse_direction(token, direction)) {
        snprintf(output, size, "ERR ARG");
        return;
    }
    if (!game->active) {
        snprintf(output, size, "ERR STATE");
        return;
    }
    if (game->completed) {
        snprintf(output, size, "ERR DONE");
        return;
    }
    history_push(game);
    game->ticks += 1;
    int dr = 0;
    int dc = 0;
    if (strcmp(direction, "N") == 0) {
        dr = -1;
    } else if (strcmp(direction, "S") == 0) {
        dr = 1;
    } else if (strcmp(direction, "E") == 0) {
        dc = 1;
    } else {
        dc = -1;
    }
    int nr = game->row + dr;
    int nc = game->col + dc;
    const Maze *maze = &game->levels[game->level - 1];
    if (nr < 0 || nr >= maze->rows || nc < 0 || nc >= maze->cols) {
        snprintf(output, size, "ERR BLOCKED");
        return;
    }
    if (maze->grid[nr][nc] == '#') {
        snprintf(output, size, "ERR BLOCKED");
        return;
    }
    game->row = nr;
    game->col = nc;
    game->moves += 1;
    if (nr == maze->exit_row && nc == maze->exit_col) {
        game->completed = 1;
        if (game->run_count < RUN_CAPACITY) {
            game->runs[game->run_count] =
                make_run(game->run_count + 1, game->level, game->ticks, game->moves);
            game->run_count += 1;
        }
    }
    const char *status = game->completed ? "COMPLETE" : "ACTIVE";
    snprintf(output, size, "OK MOVE dir=%s row=%d col=%d ticks=%d moves=%d status=%s",
             direction, game->row, game->col, game->ticks, game->moves, status);
}
