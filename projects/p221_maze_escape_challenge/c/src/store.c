#include "app.h"

Run make_run(int id, int level, int ticks, int moves) {
    Run run;
    run.run_id = id;
    run.level = level;
    run.ticks = ticks;
    run.moves = moves;
    return run;
}

void init_maze(Maze *maze, int level) {
    static const int sizes[LEVEL_COUNT] = {11, 15, 19, 23, 27};
    static const int order[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    int stack[400][2];
    int top = 0;
    maze->level = level;
    maze->rows = sizes[level - 1];
    maze->cols = sizes[level - 1];
    maze->start_row = 1;
    maze->start_col = 1;
    maze->exit_row = maze->rows - 2;
    maze->exit_col = maze->cols - 2;
    int row = 0;
    while (row < maze->rows) {
        int col = 0;
        while (col < maze->cols) {
            maze->grid[row][col] = '#';
            col += 1;
        }
        row += 1;
    }
    maze->grid[maze->start_row][maze->start_col] = '.';
    stack[0][0] = maze->start_row;
    stack[0][1] = maze->start_col;
    int rotation = (level - 1) % 4;
    while (top >= 0) {
        int current_row = stack[top][0];
        int current_col = stack[top][1];
        int found = -1;
        int next_row = 0;
        int next_col = 0;
        int step = 0;
        while (step < 4) {
            int slot = (step + rotation) % 4;
            int nr = current_row + order[slot][0] * 2;
            int nc = current_col + order[slot][1] * 2;
            step += 1;
            if (nr <= 0 || nr >= maze->rows - 1 || nc <= 0 || nc >= maze->cols - 1) {
                continue;
            }
            if (maze->grid[nr][nc] != '#') {
                continue;
            }
            found = slot;
            next_row = nr;
            next_col = nc;
            break;
        }
        if (found < 0) {
            top -= 1;
            continue;
        }
        maze->grid[current_row + order[found][0]][current_col + order[found][1]] = '.';
        maze->grid[next_row][next_col] = '.';
        top += 1;
        stack[top][0] = next_row;
        stack[top][1] = next_col;
    }
    maze->grid[maze->exit_row][maze->exit_col] = '.';
}

void init_game(Game *game) {
    game->level = 0;
    game->row = 0;
    game->col = 0;
    game->ticks = 0;
    game->moves = 0;
    game->completed = 0;
    game->active = 0;
    game->run_count = 0;
    game->history_count = 0;
    int level = 1;
    while (level <= LEVEL_COUNT) {
        init_maze(&game->levels[level - 1], level);
        level += 1;
    }
}

const Maze *current_maze(const Game *game) {
    if (!game->active) {
        return NULL;
    }
    return &game->levels[game->level - 1];
}

char cell_char(const Game *game, int row, int col) {
    const Maze *maze = current_maze(game);
    if (maze == NULL) {
        return '#';
    }
    if (row == game->row && col == game->col) {
        return 'P';
    }
    if (row == maze->exit_row && col == maze->exit_col) {
        return 'X';
    }
    if (row == maze->start_row && col == maze->start_col) {
        return 'S';
    }
    return maze->grid[row][col];
}
