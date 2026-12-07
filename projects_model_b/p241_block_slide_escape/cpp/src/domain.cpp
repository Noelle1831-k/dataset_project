#include "common.hpp"

namespace engine {
using namespace std;

Board::Board(int w, int h, Pos s, Pos e)
    : width(w), height(h), start(s), exit_pos(e), player(s) {}

Board Board::clone() const {
    Board copy;
    copy.width = width;
    copy.height = height;
    copy.start = start;
    copy.exit_pos = exit_pos;
    copy.player = player;
    copy.status = status;
    copy.moves = moves;
    copy.pushes = pushes;
    copy.undos = undos;
    copy.shifts = shifts;
    return copy;
}

bool in_bounds(const Board& board, int row, int col) {
    return row >= 0 && row < board.height && col >= 0 && col < board.width;
}

bool direction_delta(const string& text, Pos& delta) {
    string key = text;
    for (char& ch : key) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (key == "U" || key == "UP") { delta = Pos(-1, 0); return true; }
    if (key == "D" || key == "DOWN") { delta = Pos(1, 0); return true; }
    if (key == "L" || key == "LEFT") { delta = Pos(0, -1); return true; }
    if (key == "R" || key == "RIGHT") { delta = Pos(0, 1); return true; }
    return false;
}

void snap_to_exit(Board& board) {
    board.status = (board.player == board.exit_pos) ? "ESCAPED" : "ONGOING";
}

int metric_distance(const Board& board) {
    return abs(board.player.first - board.exit_pos.first) +
           abs(board.player.second - board.exit_pos.second);
}

string validate_coord(const Board& board, int row, int col) {
    if (!in_bounds(board, row, col)) {
        return "BOUNDS";
    }
    if (Pos(row, col) == board.start) {
        return "START_OCCUPIED";
    }
    if (Pos(row, col) == board.exit_pos) {
        return "EXIT_OCCUPIED";
    }
    return "";
}
}
