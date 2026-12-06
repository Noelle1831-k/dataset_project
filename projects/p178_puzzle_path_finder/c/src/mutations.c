#include "app.h"

void do_init(State *state, const TokenList *args, char *out, int capacity) {
    if (args->count < 6 || (args->count - 6) % 2 != 0) {
        snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
        return;
    }
    long long values[6];
    for (int index = 0; index < 6; index += 1) {
        if (!parse_int(args->items[index], &values[index])) {
            snprintf(out, (size_t)capacity, "ERR BAD_NUM");
            return;
        }
    }
    int width = (int)values[0];
    int height = (int)values[1];
    int sx = (int)values[2];
    int sy = (int)values[3];
    int gx = (int)values[4];
    int gy = (int)values[5];
    if (!in_bounds(width, height, sx, sy) ||
        !in_bounds(width, height, gx, gy)) {
        snprintf(out, (size_t)capacity, "ERR RANGE");
        return;
    }
    if (width < 1 || height < 1 || width > MAX_DIM || height > MAX_DIM) {
        snprintf(out, (size_t)capacity, "ERR RANGE");
        return;
    }
    if (sx == gx && sy == gy) {
        snprintf(out, (size_t)capacity, "ERR SAME_POINT");
        return;
    }
    int wall_x[MAX_DIM * MAX_DIM];
    int wall_y[MAX_DIM * MAX_DIM];
    unsigned char seen[MAX_DIM][MAX_DIM];
    memset(seen, 0, sizeof(seen));
    int wall_count = 0;
    int offset = 6;
    while (offset < args->count) {
        long long wx_value = 0;
        long long wy_value = 0;
        if (!parse_int(args->items[offset], &wx_value) ||
            !parse_int(args->items[offset + 1], &wy_value)) {
            snprintf(out, (size_t)capacity, "ERR BAD_NUM");
            return;
        }
        int wx = (int)wx_value;
        int wy = (int)wy_value;
        if (!in_bounds(width, height, wx, wy)) {
            snprintf(out, (size_t)capacity, "ERR RANGE");
            return;
        }
        if (seen[wy - 1][wx - 1]) {
            snprintf(out, (size_t)capacity, "ERR DUP_WALL");
            return;
        }
        if ((wx == sx && wy == sy) || (wx == gx && wy == gy)) {
            snprintf(out, (size_t)capacity, "ERR OCCUPIED");
            return;
        }
        seen[wy - 1][wx - 1] = 1;
        wall_x[wall_count] = wx - 1;
        wall_y[wall_count] = wy - 1;
        wall_count += 1;
        offset += 2;
    }
    state_reset(state, width, height, sx - 1, sy - 1, gx - 1, gy - 1,
                wall_count, wall_x, wall_y);
    history_clear(state);
    state->levels += 1;
    snprintf(out, (size_t)capacity,
             "OK INIT w=%d h=%d start=%d,%d goal=%d,%d walls=%d",
             width, height, sx, sy, gx, gy, wall_count);
}

void do_place(State *state, const TokenList *args, char *out, int capacity) {
    if (args->count != 3) {
        snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
        return;
    }
    long long x_value = 0;
    long long y_value = 0;
    if (!parse_int(args->items[0], &x_value) ||
        !parse_int(args->items[1], &y_value)) {
        snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
        return;
    }
    char direction = parse_dir(args->items[2]);
    if (direction == '\0') {
        snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
        return;
    }
    int x = (int)x_value;
    int y = (int)y_value;
    if (!state_coord_inside(state, x, y)) {
        snprintf(out, (size_t)capacity, "ERR RANGE");
        return;
    }
    int px = x - 1;
    int py = y - 1;
    if (state_wall_at(state, px, py) || state_is_goal(state, px, py) ||
        state_arrow_at(state, px, py) != '\0') {
        snprintf(out, (size_t)capacity, "ERR OCCUPIED");
        return;
    }
    state_set_arrow(state, px, py, direction);
    Action action;
    action.kind = 'P';
    action.x = px;
    action.y = py;
    action.direction = '\0';
    action.moves = 0;
    action.won = 0;
    history_push(state, &action);
    state->places += 1;
    snprintf(out, (size_t)capacity, "OK PLACE %d %d %c arrows=%d",
             x, y, direction, state->arrow_count);
}

void do_rotate(State *state, const TokenList *args, char *out, int capacity) {
    if (args->count != 2) {
        snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
        return;
    }
    long long x_value = 0;
    long long y_value = 0;
    if (!parse_int(args->items[0], &x_value) ||
        !parse_int(args->items[1], &y_value)) {
        snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
        return;
    }
    int x = (int)x_value;
    int y = (int)y_value;
    if (!state_coord_inside(state, x, y)) {
        snprintf(out, (size_t)capacity, "ERR RANGE");
        return;
    }
    int px = x - 1;
    int py = y - 1;
    char before = state_arrow_at(state, px, py);
    if (before == '\0') {
        snprintf(out, (size_t)capacity, "ERR NO_ARROW");
        return;
    }
    char after = rotate_dir(before);
    state_set_arrow(state, px, py, after);
    Action action;
    action.kind = 'R';
    action.x = px;
    action.y = py;
    action.direction = before;
    action.moves = 0;
    action.won = 0;
    history_push(state, &action);
    state->rotates += 1;
    snprintf(out, (size_t)capacity, "OK ROTATE %d %d %c->%c arrows=%d",
             x, y, before, after, state->arrow_count);
}

void do_step(State *state, const TokenList *args, char *out, int capacity) {
    if (args->count != 0) {
        snprintf(out, (size_t)capacity, "ERR BAD_ARGS");
        return;
    }
    if (state->won) {
        snprintf(out, (size_t)capacity, "ERR ALREADY_WON");
        return;
    }
    int px = state->pos_x;
    int py = state->pos_y;
    char direction = state_arrow_at(state, px, py);
    if (direction == '\0') {
        snprintf(out, (size_t)capacity, "ERR NO_ARROW");
        return;
    }
    int nx = px;
    int ny = py;
    if (direction == 'U') {
        ny -= 1;
    } else if (direction == 'D') {
        ny += 1;
    } else if (direction == 'L') {
        nx -= 1;
    } else {
        nx += 1;
    }
    if (!state_in_bounds(state, nx, ny) || state_wall_at(state, nx, ny)) {
        snprintf(out, (size_t)capacity, "ERR BLOCKED");
        return;
    }
    Action action;
    action.kind = 'S';
    action.x = px;
    action.y = py;
    action.direction = '\0';
    action.moves = state->moves;
    action.won = state->won ? 1 : 0;
    history_push(state, &action);
    state->pos_x = nx;
    state->pos_y = ny;
    state->moves += 1;
    state->steps += 1;
    if (state_is_goal(state, nx, ny)) {
        state->won = 1;
        state->wins += 1;
        snprintf(out, (size_t)capacity, "OK STEP pos=%d,%d moves=%d WIN",
                 nx + 1, ny + 1, state->moves);
        return;
    }
    snprintf(out, (size_t)capacity, "OK STEP pos=%d,%d moves=%d",
             nx + 1, ny + 1, state->moves);
}
