#include "app.h"

void state_init(State *state) {
    memset(state, 0, sizeof(State));
    state->active = 0;
}

void state_reset(State *state, int width, int height, int sx, int sy,
                 int gx, int gy, int wall_count, const int *wall_x,
                 const int *wall_y) {
    state->active = 1;
    state->width = width;
    state->height = height;
    state->start_x = sx;
    state->start_y = sy;
    state->goal_x = gx;
    state->goal_y = gy;
    state->pos_x = sx;
    state->pos_y = sy;
    state->arrow_count = 0;
    state->wall_count = wall_count;
    state->moves = 0;
    state->won = 0;
    state->history_count = 0;
    for (int y = 0; y < MAX_DIM; y += 1) {
        for (int x = 0; x < MAX_DIM; x += 1) {
            state->walls[y][x] = 0;
            state->arrows[y][x] = '\0';
        }
    }
    for (int index = 0; index < wall_count; index += 1) {
        state->walls[wall_y[index]][wall_x[index]] = 1;
    }
}

int state_in_bounds(const State *state, int x, int y) {
    return x >= 0 && x < state->width && y >= 0 && y < state->height;
}

int state_wall_at(const State *state, int x, int y) {
    if (!state_in_bounds(state, x, y)) {
        return 1;
    }
    return state->walls[y][x] != 0;
}

char state_arrow_at(const State *state, int x, int y) {
    if (!state_in_bounds(state, x, y)) {
        return '\0';
    }
    return state->arrows[y][x];
}

void state_set_arrow(State *state, int x, int y, char direction) {
    if (!state_in_bounds(state, x, y)) {
        return;
    }
    char old = state->arrows[y][x];
    if (old != '\0' && direction == '\0') {
        state->arrow_count -= 1;
    } else if (old == '\0' && direction != '\0') {
        state->arrow_count += 1;
    }
    state->arrows[y][x] = direction;
}

int state_is_goal(const State *state, int x, int y) {
    return x == state->goal_x && y == state->goal_y;
}

int state_coord_inside(const State *state, int x, int y) {
    return in_bounds(state->width, state->height, x, y);
}
