#include "app.h"

void arrow_target(int x, int y, char direction, int *nx, int *ny) {
    *nx = x;
    *ny = y;
    if (direction == 'U') {
        *ny -= 1;
    } else if (direction == 'D') {
        *ny += 1;
    } else if (direction == 'L') {
        *nx -= 1;
    } else {
        *nx += 1;
    }
}

void trace_chain(const State *state, int *reachable, int *path_length) {
    *reachable = 0;
    *path_length = -1;
    if (!state->active) {
        return;
    }
    unsigned char visited[MAX_DIM][MAX_DIM];
    memset(visited, 0, sizeof(visited));
    int x = state->start_x;
    int y = state->start_y;
    int steps = 0;
    int limit = state->width * state->height;
    while (steps <= limit) {
        if (!state_in_bounds(state, x, y) || state_wall_at(state, x, y)) {
            return;
        }
        if (visited[y][x]) {
            return;
        }
        visited[y][x] = 1;
        char direction = state_arrow_at(state, x, y);
        if (direction == '\0') {
            return;
        }
        int nx = 0;
        int ny = 0;
        arrow_target(x, y, direction, &nx, &ny);
        x = nx;
        y = ny;
        steps += 1;
        if (state_is_goal(state, x, y)) {
            *reachable = 1;
            *path_length = steps;
            return;
        }
    }
}
