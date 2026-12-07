#include "common.h"

static const char *const INIT_KEYS[] = {"size", "start", "goal"};
static const char *const WALL_KEYS[] = {"x", "y"};
static const char *const PLACE_KEYS[] = {"id", "x", "y", "dir"};
static const char *const ROTATE_KEYS[] = {"id", "steps"};
static const char *const STEP_KEYS[] = {"n"};
static const char *const REMOVE_KEYS[] = {"id"};

static StatusCode read_bounded(const Pair *pairs, int npairs, const char *key,
                               bool required, long long *value) {
    const char *raw = lex_lookup(pairs, npairs, key);
    if (raw == NULL) {
        return required ? ST_MISSING_ARG : ST_OK;
    }
    if (!lex_decode_int(raw, value)) {
        return ST_BAD_TYPE;
    }
    return ST_OK;
}

StatusCode ops_init(Registry *reg, const Pair *pairs, int npairs,
                    char *out, size_t out_size) {
    if (lex_reject_unknown(pairs, npairs, INIT_KEYS, 3)) {
        return ST_BAD_ARG;
    }
    long long size = 0;
    StatusCode code = read_bounded(pairs, npairs, "size", true, &size);
    if (code != ST_OK) {
        return code;
    }
    const char *raw_start = lex_lookup(pairs, npairs, "start");
    const char *raw_goal = lex_lookup(pairs, npairs, "goal");
    if (raw_start == NULL || raw_goal == NULL) {
        return ST_MISSING_ARG;
    }
    int sx = 0;
    int sy = 0;
    int gx = 0;
    int gy = 0;
    if (!lex_decode_cell(raw_start, &sx, &sy) ||
        !lex_decode_cell(raw_goal, &gx, &gy)) {
        return ST_BAD_TYPE;
    }
    if (size < MIN_SIZE || size > MAX_SIZE) {
        return ST_RANGE;
    }
    if (sx == gx && sy == gy) {
        return ST_BAD_CELL;
    }
    if (!dom_valid_cell((int)size, sx, sy) ||
        !dom_valid_cell((int)size, gx, gy)) {
        return ST_RANGE;
    }
    reg_reset(reg, (int)size, sx, sy, gx, gy);
    snprintf(out, out_size, "INIT size=%d start=%d,%d goal=%d,%d",
             (int)size, sx, sy, gx, gy);
    return ST_OK;
}

StatusCode ops_wall(Registry *reg, const Pair *pairs, int npairs,
                    char *out, size_t out_size) {
    if (!reg->active) {
        return ST_NO_LEVEL;
    }
    if (lex_reject_unknown(pairs, npairs, WALL_KEYS, 2)) {
        return ST_BAD_ARG;
    }
    long long x = 0;
    long long y = 0;
    StatusCode code = read_bounded(pairs, npairs, "x", true, &x);
    if (code != ST_OK) {
        return code;
    }
    code = read_bounded(pairs, npairs, "y", true, &y);
    if (code != ST_OK) {
        return code;
    }
    if (!reg_in_bounds(reg, (int)x, (int)y)) {
        return ST_RANGE;
    }
    if (((int)x == reg->start_x && (int)y == reg->start_y) ||
        ((int)x == reg->goal_x && (int)y == reg->goal_y)) {
        return ST_BAD_CELL;
    }
    if (reg_arrow_at(reg, (int)x, (int)y) != NULL) {
        return ST_OCCUPIED;
    }
    int on = 0;
    if (reg->walls[(int)x][(int)y]) {
        reg->walls[(int)x][(int)y] = false;
        reg->wall_count--;
    } else {
        reg->walls[(int)x][(int)y] = true;
        reg->wall_count++;
        on = 1;
    }
    snprintf(out, out_size, "WALL x=%d y=%d on=%d count=%d",
             (int)x, (int)y, on, reg->wall_count);
    return ST_OK;
}

StatusCode ops_place(Registry *reg, const Pair *pairs, int npairs,
                     char *out, size_t out_size) {
    if (!reg->active) {
        return ST_NO_LEVEL;
    }
    if (lex_reject_unknown(pairs, npairs, PLACE_KEYS, 4)) {
        return ST_BAD_ARG;
    }
    const char *raw_id = lex_lookup(pairs, npairs, "id");
    const char *raw_x = lex_lookup(pairs, npairs, "x");
    const char *raw_y = lex_lookup(pairs, npairs, "y");
    const char *raw_dir = lex_lookup(pairs, npairs, "dir");
    if (raw_id == NULL || raw_x == NULL || raw_y == NULL || raw_dir == NULL) {
        return ST_MISSING_ARG;
    }
    char ident[ID_MAX + 1];
    if (!lex_decode_ident(raw_id, ident, sizeof(ident))) {
        return ST_BAD_ID;
    }
    long long x = 0;
    long long y = 0;
    StatusCode code = read_bounded(pairs, npairs, "x", true, &x);
    if (code != ST_OK) {
        return code;
    }
    code = read_bounded(pairs, npairs, "y", true, &y);
    if (code != ST_OK) {
        return code;
    }
    int dir = dom_dir_index(raw_dir);
    if (dir < 0) {
        return ST_BAD_ARG;
    }
    if (reg_find_arrow(reg, ident) != NULL) {
        return ST_DUP_ID;
    }
    if (!reg_in_bounds(reg, (int)x, (int)y)) {
        return ST_RANGE;
    }
    if (reg->walls[(int)x][(int)y] || reg_arrow_at(reg, (int)x, (int)y) != NULL) {
        return ST_OCCUPIED;
    }
    if (!reg_add_arrow(reg, ident, (int)x, (int)y, dir)) {
        return ST_FULL;
    }
    snprintf(out, out_size, "PLACE id=%s x=%d y=%d dir=%s count=%d",
             ident, (int)x, (int)y, dom_dir_name(dir), reg->arrow_count);
    return ST_OK;
}

StatusCode ops_rotate(Registry *reg, const Pair *pairs, int npairs,
                      char *out, size_t out_size) {
    if (!reg->active) {
        return ST_NO_LEVEL;
    }
    if (lex_reject_unknown(pairs, npairs, ROTATE_KEYS, 2)) {
        return ST_BAD_ARG;
    }
    const char *raw_id = lex_lookup(pairs, npairs, "id");
    if (raw_id == NULL) {
        return ST_MISSING_ARG;
    }
    char ident[ID_MAX + 1];
    if (!lex_decode_ident(raw_id, ident, sizeof(ident))) {
        return ST_BAD_ID;
    }
    long long steps = 1;
    StatusCode code = read_bounded(pairs, npairs, "steps", false, &steps);
    if (code != ST_OK) {
        return code;
    }
    if (steps < 0 || steps > 999) {
        return ST_RANGE;
    }
    Arrow *arrow = reg_find_arrow(reg, ident);
    if (arrow == NULL) {
        return ST_NOT_FOUND;
    }
    arrow->dir = dom_rotate_index(arrow->dir, (int)steps);
    snprintf(out, out_size, "ROTATE id=%s dir=%s steps=%d",
             ident, dom_dir_name(arrow->dir), (int)(steps % 4));
    return ST_OK;
}

StatusCode ops_step(Registry *reg, const Pair *pairs, int npairs,
                    char *out, size_t out_size) {
    if (!reg->active) {
        return ST_NO_LEVEL;
    }
    if (lex_reject_unknown(pairs, npairs, STEP_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    long long count = 1;
    StatusCode code = read_bounded(pairs, npairs, "n", false, &count);
    if (code != ST_OK) {
        return code;
    }
    if (count < 1 || count > 999) {
        return ST_RANGE;
    }
    if (reg->status != RUN_RUNNING) {
        return ST_STATE;
    }
    int moved = 0;
    while (moved < (int)count && reg->status == RUN_RUNNING) {
        Arrow *arrow = reg_arrow_at(reg, reg->pos_x, reg->pos_y);
        if (arrow == NULL) {
            reg->status = RUN_STUCK;
            break;
        }
        int dx = 0;
        int dy = 0;
        dom_arrow_delta(arrow->dir, &dx, &dy);
        int nx = reg->pos_x + dx;
        int ny = reg->pos_y + dy;
        if (!reg_in_bounds(reg, nx, ny) || reg->walls[nx][ny]) {
            reg->status = RUN_STUCK;
            break;
        }
        reg->pos_x = nx;
        reg->pos_y = ny;
        reg->ticks++;
        moved++;
        if (reg->pos_x == reg->goal_x && reg->pos_y == reg->goal_y) {
            reg->status = RUN_COMPLETE;
            break;
        }
    }
    reg->steps++;
    snprintf(out, out_size, "STEP ticks=%d pos=%d,%d status=%s",
             reg->ticks, reg->pos_x, reg->pos_y, dom_status_name(reg->status));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, const Pair *pairs, int npairs,
                      char *out, size_t out_size) {
    if (!reg->active) {
        return ST_NO_LEVEL;
    }
    if (lex_reject_unknown(pairs, npairs, REMOVE_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    const char *raw_id = lex_lookup(pairs, npairs, "id");
    if (raw_id == NULL) {
        return ST_MISSING_ARG;
    }
    char ident[ID_MAX + 1];
    if (!lex_decode_ident(raw_id, ident, sizeof(ident))) {
        return ST_BAD_ID;
    }
    if (!reg_remove_arrow(reg, ident)) {
        return ST_NOT_FOUND;
    }
    snprintf(out, out_size, "REMOVE id=%s count=%d", ident, reg->arrow_count);
    return ST_OK;
}

StatusCode ops_undo(Registry *reg, Journal *journal, const Pair *pairs,
                    int npairs, char *out, size_t out_size) {
    if (lex_reject_unknown(pairs, npairs, STEP_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    long long count = 1;
    StatusCode code = read_bounded(pairs, npairs, "n", false, &count);
    if (code != ST_OK) {
        return code;
    }
    if (count < 1 || count > 999) {
        return ST_RANGE;
    }
    if (journal->depth == 0) {
        return ST_EMPTY;
    }
    Snapshot restored;
    int taken = jrn_replay(journal, (int)count, &restored);
    reg_restore(reg, &restored);
    snprintf(out, out_size, "UNDO n=%d depth=%d status=%s pos=%d,%d ticks=%d",
             taken, journal->depth, dom_status_name(reg->status),
             reg->pos_x, reg->pos_y, reg->ticks);
    return ST_OK;
}
