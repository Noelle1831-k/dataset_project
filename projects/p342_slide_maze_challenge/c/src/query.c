#include "app.h"

int count_cells(Level *level, char wanted) {
    int total = 0;
    int y;
    int x;
    for (y = 0; y < level->rows; y += 1) {
        for (x = 0; x < level->cols; x += 1) {
            if (level->grid[y][x] == wanted) {
                total += 1;
            }
        }
    }
    return total;
}

void print_state(Level *level) {
    int stars_left = count_cells(level, '*');
    int traps_left = count_cells(level, 'T');
    const char *status = level->status == 1 ? "SOLVED" : "PLAYING";
    printf("STATE %s %s %d %d %d %d %d %d %d %d\n", level->id, status,
           level->moves, level->score, level->stars, level->traps, level->px,
           level->py, stars_left, traps_left);
}
