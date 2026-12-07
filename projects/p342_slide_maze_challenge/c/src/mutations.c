#include "app.h"

void apply_move(Level *level, char direction, int steps) {
    history_push(level);
    level->moves += 1;
    int dx = 0;
    int dy = 0;
    if (direction == 'U') {
        dy = -1;
    } else if (direction == 'D') {
        dy = 1;
    } else if (direction == 'L') {
        dx = -1;
    } else {
        dx = 1;
    }
    int tick;
    for (tick = 0; tick < steps; tick += 1) {
        int nx = level->px + dx;
        int ny = level->py + dy;
        if (nx < 0 || ny < 0 || nx >= level->cols || ny >= level->rows) {
            break;
        }
        if (level->grid[ny][nx] == '#') {
            break;
        }
        char cell = level->grid[ny][nx];
        level->grid[level->py][level->px] = '.';
        level->px = nx;
        level->py = ny;
        if (cell == '*') {
            level->stars += 1;
            level->score += 10;
        } else if (cell == 'T') {
            level->traps += 1;
            level->score -= 5;
        } else if (cell == 'E') {
            level->status = 1;
            level->score += 20;
        }
        level->grid[ny][nx] = 'P';
        if (cell == 'T' || cell == 'E') {
            break;
        }
    }
}
