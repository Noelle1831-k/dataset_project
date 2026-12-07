#include "app.h"

void init_command(Board *board, History *hist, int scenario, int rows,
                  int cols, char *out, size_t cap) {
    if (scenario < SCENARIO_MIN || scenario > SCENARIO_MAX) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (!valid_dimension(rows, MAX_ROWS)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (!valid_dimension(cols, MAX_COLS)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    init_board(board, scenario, rows, cols);
    history_clear(hist);
    snprintf(out, cap, "OK INIT %d %d %d %d", scenario, rows, cols,
             board->energy);
}

const char *validate_place(const Board *board, int r, int c, int value) {
    if (!in_board(board->rows, board->cols, r, c)) {
        return "ERR RANGE";
    }
    if (!valid_value(value)) {
        return "ERR RANGE";
    }
    if (board->tok[r][c] != 0) {
        return "ERR OCCUPIED";
    }
    return "";
}

void do_place(Board *board, History *hist, int r, int c, int value,
              char *out, size_t cap) {
    const char *err = validate_place(board, r, c, value);
    if (err[0] != '\0') {
        snprintf(out, cap, "%s", err);
        return;
    }
    history_push(hist, board);
    board->tok[r][c] = value;
    board->placed += 1;
    snprintf(out, cap, "OK PLACE %d %d %d", r, c, value);
}

const char *validate_move(const Board *board, int dr, int dc) {
    if (dr < -1 || dr > 1 || dc < -1 || dc > 1) {
        return "ERR STEP";
    }
    int span = abs(dr) + abs(dc);
    if (span != 1) {
        return "ERR STEP";
    }
    int nr = board->pr + dr;
    int nc = board->pc + dc;
    if (!in_board(board->rows, board->cols, nr, nc)) {
        return "ERR RANGE";
    }
    return "";
}

int collect_token(Board *board, int r, int c) {
    if (board->tok[r][c] == 0) {
        return 0;
    }
    int gained = board->tok[r][c];
    board->tok[r][c] = 0;
    board->score += gained;
    board->collected += 1;
    return gained;
}

void do_move(Board *board, History *hist, int dr, int dc,
             char *out, size_t cap) {
    const char *err = validate_move(board, dr, dc);
    if (err[0] != '\0') {
        snprintf(out, cap, "%s", err);
        return;
    }
    int nr = board->pr + dr;
    int nc = board->pc + dc;
    int cost = board->cost[nr][nc];
    if (board->energy < cost) {
        snprintf(out, cap, "ERR ENERGY");
        return;
    }
    history_push(hist, board);
    board->energy -= cost;
    board->turn += 1;
    board->pr = nr;
    board->pc = nc;
    board->vis[nr][nc] = 1;
    collect_token(board, nr, nc);
    snprintf(out, cap, "OK MOVE %d %d %d %d", nr, nc, board->energy,
             board->score);
}

bool mission_complete(const Board *board) {
    if (board->placed <= 0) {
        return false;
    }
    return board->collected >= board->placed;
}
