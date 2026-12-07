#include "app.hpp"

namespace jigsaw {

bool querySlot(const Board &board, int row, int col, int &owner, std::string &code) {
    int idx = board.indexOf(row, col);
    if (idx < 0) {
        code = "RANGE";
        return false;
    }
    owner = board.slots[static_cast<std::size_t>(idx)];
    return true;
}

bool queryPiece(const Board &board, int pid, Piece &out, std::string &code) {
    const Piece *piece = board.getPiece(pid);
    if (piece == NULL) {
        code = "UNKNOWN_ID";
        return false;
    }
    out = *piece;
    return true;
}

int queryCorrect(const Board &board) {
    return board.correctCount();
}

int queryEmpty(const Board &board) {
    return board.total - board.placedCount();
}

bool queryRow(const Board &board, int row, int &filled, int &capacity, std::string &code) {
    if (row < 0 || row >= board.rows) {
        code = "RANGE";
        return false;
    }
    filled = 0;
    for (int col = 0; col < board.cols; ++col) {
        int idx = row * board.cols + col;
        if (board.slots[static_cast<std::size_t>(idx)] != 0) {
            filled += 1;
        }
    }
    capacity = board.cols;
    return true;
}

bool queryCol(const Board &board, int col, int &filled, int &capacity, std::string &code) {
    if (col < 0 || col >= board.cols) {
        code = "RANGE";
        return false;
    }
    filled = 0;
    for (int row = 0; row < board.rows; ++row) {
        int idx = row * board.cols + col;
        if (board.slots[static_cast<std::size_t>(idx)] != 0) {
            filled += 1;
        }
    }
    capacity = board.rows;
    return true;
}

std::vector<int> scanMisrotated(const Board &board) {
    std::vector<int> found;
    for (std::size_t i = 0; i < board.pieces.size(); ++i) {
        const Piece &piece = board.pieces[i];
        if (piece.placed < 0) {
            continue;
        }
        if (!piece.atHome(board.rows, board.cols)) {
            continue;
        }
        if (piece.rot == 0) {
            continue;
        }
        found.push_back(piece.pid);
    }
    return found;
}

int scanNeighbours(const Board &board, int row, int col) {
    const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int occupied = 0;
    for (int i = 0; i < 4; ++i) {
        int nr = row + dirs[i][0];
        int nc = col + dirs[i][1];
        int idx = board.indexOf(nr, nc);
        if (idx < 0) {
            continue;
        }
        if (board.slots[static_cast<std::size_t>(idx)] != 0) {
            occupied += 1;
        }
    }
    return occupied;
}

}  // namespace jigsaw
