#include "common.h"

static Run *active_run(Registry *registry, StatusCode *status) {
    Run *run = reg_active(registry);
    if (run == NULL) {
        *status = ST_NO_ACTIVE;
        return NULL;
    }
    return run;
}

StatusCode ops_init(Registry *registry, Journal *journal, const Args *args, Lines *lines) {
    static const char *const allowed[] = {"level", "target"};
    int64_t level = 0;
    int64_t target;
    bool present = false;
    Run *run;
    StatusCode status = lex_ensure_keys(args, allowed, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "level", true, 0, 1, 5, &level, &present);
    if (status != ST_OK) {
        return status;
    }
    target = 5 + 5 * level;
    status = lex_int(args, "target", false, target, 1, 60, &target, &present);
    if (status != ST_OK) {
        return status;
    }
    reg_abandon_active(registry);
    run = reg_create(registry, level, target);
    if (run == NULL) {
        return ST_BAD_VALUE;
    }
    jrn_reset(journal);
    lines_add(lines, "OK run=%" PRId64 " level=%" PRId64 " target=%" PRId64
               " hand=%c,%c,%c", run->id, run->level, run->target,
               run->hand[0], run->hand[1], run->hand[2]);
    return ST_OK;
}

StatusCode ops_place(Registry *registry, Journal *journal, const Args *args, Lines *lines) {
    static const char *const allowed[] = {"slot", "row", "col"};
    int64_t slot_value;
    int64_t row_value;
    int64_t col_value;
    bool present = false;
    Run *run;
    const Shape *shape;
    int slot;
    int row;
    int col;
    int index;
    int base;
    int cleared;
    int64_t delta;
    StatusCode status = lex_ensure_keys(args, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "slot", true, 0, 0, 2, &slot_value, &present);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "row", true, 0, 0, 7, &row_value, &present);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "col", true, 0, 0, 7, &col_value, &present);
    if (status != ST_OK) {
        return status;
    }
    run = active_run(registry, &status);
    if (run == NULL) {
        return status;
    }
    if (strcmp(run->status, "active") != 0) {
        return ST_GAME_OVER;
    }
    slot = (int)slot_value;
    row = (int)row_value;
    col = (int)col_value;
    shape = dom_shape(run->hand[slot]);
    for (index = 0; index < shape->count; index++) {
        int r = row + shape->cells[index].dr;
        int c = col + shape->cells[index].dc;
        if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) {
            return ST_BOUNDS;
        }
    }
    if (!dom_fits(run, shape, row, col)) {
        return ST_OCCUPIED;
    }
    jrn_capture(journal, run);
    for (index = 0; index < shape->count; index++) {
        run->board[row + shape->cells[index].dr][col + shape->cells[index].dc] = 1;
    }
    base = shape->count * 2;
    cleared = dom_clear_lines(run);
    run->combo = cleared > 0 ? run->combo + 1 : 0;
    delta = base + 5LL * cleared * (cleared + 1);
    run->score += delta;
    run->lines += cleared;
    run->moves++;
    dom_advance_hand(run, slot);
    if (run->lines >= run->target) {
        strcpy(run->status, "complete");
    } else if (!dom_any_placement(run)) {
        strcpy(run->status, "stuck");
    } else {
        strcpy(run->status, "active");
    }
    lines_add(lines, "OK run=%" PRId64 " move=%" PRId64 " slot=%d shape=%c"
               " cells=%d lines=%d score=%" PRId64 " status=%s",
               run->id, run->moves, slot, shape->id, shape->count, cleared,
               run->score, run->status);
    return ST_OK;
}

StatusCode ops_undo(Registry *registry, Journal *journal, const Args *args, Lines *lines) {
    static const char *const allowed[] = {"count"};
    int64_t count = 1;
    bool present = false;
    int applied;
    Run *run;
    StatusCode status = lex_ensure_keys(args, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "count", false, 1, 1, 5, &count, &present);
    if (status != ST_OK) {
        return status;
    }
    run = active_run(registry, &status);
    if (run == NULL) {
        return status;
    }
    applied = jrn_rollback(journal, run, (int)count);
    if (applied == 0) {
        return ST_EMPTY;
    }
    lines_add(lines, "OK undo=%d run=%" PRId64 " move=%" PRId64
               " score=%" PRId64 " lines=%" PRId64 " status=%s",
               applied, run->id, run->moves, run->score, run->lines, run->status);
    return ST_OK;
}
