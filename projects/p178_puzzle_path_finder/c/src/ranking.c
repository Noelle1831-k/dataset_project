#include "app.h"

static int move_distance(const State *state, int x, int y) {
    int dx = x - state->goal_x;
    int dy = y - state->goal_y;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

void ranked_moves(const State *state, int x, int y, int *count,
                  char *dirs, int *xs, int *ys) {
    const char candidates[4] = {'U', 'R', 'D', 'L'};
    *count = 0;
    for (int index = 0; index < 4; index += 1) {
        char direction = candidates[index];
        int nx = x;
        int ny = y;
        if (direction == 'U') {
            ny -= 1;
        } else if (direction == 'R') {
            nx += 1;
        } else if (direction == 'D') {
            ny += 1;
        } else {
            nx -= 1;
        }
        if (!state_in_bounds(state, nx, ny) || state_wall_at(state, nx, ny)) {
            continue;
        }
        dirs[*count] = direction;
        xs[*count] = nx;
        ys[*count] = ny;
        *count += 1;
    }
    for (int i = 0; i < *count; i += 1) {
        int best = i;
        for (int j = i + 1; j < *count; j += 1) {
            int dj = move_distance(state, xs[j], ys[j]);
            int db = move_distance(state, xs[best], ys[best]);
            int better = 0;
            if (dj < db) {
                better = 1;
            } else if (dj == db && ys[j] < ys[best]) {
                better = 1;
            } else if (dj == db && ys[j] == ys[best] && xs[j] < xs[best]) {
                better = 1;
            }
            if (better) {
                best = j;
            }
        }
        if (best != i) {
            char dir_temp = dirs[i];
            int x_temp = xs[i];
            int y_temp = ys[i];
            dirs[i] = dirs[best];
            xs[i] = xs[best];
            ys[i] = ys[best];
            dirs[best] = dir_temp;
            xs[best] = x_temp;
            ys[best] = y_temp;
        }
    }
}

int optimal_distance(const State *state) {
    if (!state->active) {
        return -1;
    }
    int distance[MAX_DIM][MAX_DIM];
    for (int y = 0; y < MAX_DIM; y += 1) {
        for (int x = 0; x < MAX_DIM; x += 1) {
            distance[y][x] = -1;
        }
    }
    int queue_x[MAX_DIM * MAX_DIM];
    int queue_y[MAX_DIM * MAX_DIM];
    int queue_d[MAX_DIM * MAX_DIM];
    int head = 0;
    int tail = 0;
    queue_x[tail] = state->start_x;
    queue_y[tail] = state->start_y;
    queue_d[tail] = 0;
    distance[state->start_y][state->start_x] = 0;
    tail += 1;
    while (head < tail) {
        int x = queue_x[head];
        int y = queue_y[head];
        int steps = queue_d[head];
        head += 1;
        if (state_is_goal(state, x, y)) {
            return steps;
        }
        int count = 0;
        char dirs[4];
        int xs[4];
        int ys[4];
        ranked_moves(state, x, y, &count, dirs, xs, ys);
        for (int index = 0; index < count; index += 1) {
            int nx = xs[index];
            int ny = ys[index];
            if (distance[ny][nx] == -1) {
                distance[ny][nx] = steps + 1;
                queue_x[tail] = nx;
                queue_y[tail] = ny;
                queue_d[tail] = steps + 1;
                tail += 1;
            }
        }
    }
    return -1;
}
