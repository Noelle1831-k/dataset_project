#include "app.hpp"

namespace jigsaw {

Piece::Piece() {
    pid = 0;
    homeR = 0;
    homeC = 0;
    rot = 0;
    placed = -1;
    locked = 0;
}

Piece::Piece(int id, int r, int c) {
    pid = id;
    homeR = r;
    homeC = c;
    rot = 0;
    placed = -1;
    locked = 0;
}

bool Piece::isCorrect() const {
    if (placed < 0) {
        return false;
    }
    return rot == 0;
}

bool Piece::atHome(int rows, int cols) const {
    (void)rows;
    if (placed < 0) {
        return false;
    }
    int home = homeR * cols + homeC;
    return placed == home;
}

Board::Board(int r, int c) {
    rows = r;
    cols = c;
    total = r * c;
    slots.assign(static_cast<std::size_t>(total), 0);
    pieces.clear();
    int pid = 1;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            pieces.push_back(Piece(pid, row, col));
            pid += 1;
        }
    }
}

int Board::indexOf(int row, int col) const {
    if (row < 0 || col < 0) {
        return -1;
    }
    if (row >= rows || col >= cols) {
        return -1;
    }
    return row * cols + col;
}

Piece *Board::getPiece(int pid) {
    if (pid < 1 || pid > total) {
        return NULL;
    }
    return &pieces[static_cast<std::size_t>(pid - 1)];
}

const Piece *Board::getPiece(int pid) const {
    if (pid < 1 || pid > total) {
        return NULL;
    }
    return &pieces[static_cast<std::size_t>(pid - 1)];
}

int Board::slotOwner(int row, int col) const {
    int idx = indexOf(row, col);
    if (idx < 0) {
        return 0;
    }
    return slots[static_cast<std::size_t>(idx)];
}

bool Board::isEmptySlot(int row, int col) const {
    return slotOwner(row, col) == 0;
}

int Board::placedCount() const {
    int count = 0;
    for (std::size_t i = 0; i < pieces.size(); ++i) {
        if (pieces[i].placed >= 0) {
            count += 1;
        }
    }
    return count;
}

int Board::correctCount() const {
    int count = 0;
    for (std::size_t i = 0; i < pieces.size(); ++i) {
        if (pieces[i].isCorrect()) {
            count += 1;
        }
    }
    return count;
}

int Board::rotationSum() const {
    int total_rot = 0;
    for (std::size_t i = 0; i < pieces.size(); ++i) {
        total_rot += pieces[i].rot;
    }
    return total_rot;
}

bool Board::detach(int pid) {
    Piece *piece = getPiece(pid);
    if (piece == NULL) {
        return false;
    }
    if (piece->placed >= 0) {
        slots[static_cast<std::size_t>(piece->placed)] = 0;
        piece->placed = -1;
    }
    return true;
}

bool Board::attach(int pid, int row, int col) {
    Piece *piece = getPiece(pid);
    int idx = indexOf(row, col);
    if (piece == NULL || idx < 0) {
        return false;
    }
    detach(pid);
    piece->placed = idx;
    slots[static_cast<std::size_t>(idx)] = pid;
    return true;
}

}  // namespace jigsaw
