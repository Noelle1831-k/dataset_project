#include "app.hpp"

std::string validatePlace(const Board &board, int r, int c, int value) {
    if (!inBoard(board.rows, board.cols, r, c)) {
        return "ERR RANGE";
    }
    if (!validValue(value)) {
        return "ERR RANGE";
    }
    if (board.tok[r][c] != 0) {
        return "ERR OCCUPIED";
    }
    return "";
}

std::string doPlace(Board &board, History &hist, int r, int c, int value) {
    std::string err = validatePlace(board, r, c, value);
    if (!err.empty()) {
        return err;
    }
    hist.push(board);
    board.tok[r][c] = value;
    board.placed += 1;
    return "OK PLACE " + std::to_string(r) + " " + std::to_string(c) + " " +
           std::to_string(value);
}

std::string validateMove(const Board &board, int dr, int dc) {
    if (dr < -1 || dr > 1 || dc < -1 || dc > 1) {
        return "ERR STEP";
    }
    int span = std::abs(dr) + std::abs(dc);
    if (span != 1) {
        return "ERR STEP";
    }
    int nr = board.pr + dr;
    int nc = board.pc + dc;
    if (!inBoard(board.rows, board.cols, nr, nc)) {
        return "ERR RANGE";
    }
    return "";
}

int collectToken(Board &board, int r, int c) {
    if (board.tok[r][c] == 0) {
        return 0;
    }
    int gained = board.tok[r][c];
    board.tok[r][c] = 0;
    board.score += gained;
    board.collected += 1;
    return gained;
}

std::string doMove(Board &board, History &hist, int dr, int dc) {
    std::string err = validateMove(board, dr, dc);
    if (!err.empty()) {
        return err;
    }
    int nr = board.pr + dr;
    int nc = board.pc + dc;
    int cost = board.cost[nr][nc];
    if (board.energy < cost) {
        return "ERR ENERGY";
    }
    hist.push(board);
    board.energy -= cost;
    board.turn += 1;
    board.pr = nr;
    board.pc = nc;
    board.vis[nr][nc] = 1;
    collectToken(board, nr, nc);
    return "OK MOVE " + std::to_string(nr) + " " + std::to_string(nc) + " " +
           std::to_string(board.energy) + " " + std::to_string(board.score);
}

bool missionComplete(const Board &board) {
    if (board.placed <= 0) {
        return false;
    }
    return board.collected >= board.placed;
}
