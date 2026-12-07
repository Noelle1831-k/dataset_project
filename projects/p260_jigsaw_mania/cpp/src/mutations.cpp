#include "app.hpp"

namespace jigsaw {

void recomputeLock(Piece &piece) {
    if (piece.isCorrect()) {
        piece.locked = 1;
    } else {
        piece.locked = 0;
    }
}

Board *createBoard(History &journal, int rows, int cols) {
    journal.clear();
    return new Board(rows, cols);
}

bool doPlace(Board &board, History &journal, int pid, int row, int col, int rot, std::string &code) {
    Piece *piece = board.getPiece(pid);
    if (piece == NULL) {
        code = "UNKNOWN_ID";
        return false;
    }
    int idx = board.indexOf(row, col);
    if (idx < 0) {
        code = "RANGE";
        return false;
    }
    int owner = board.slots[static_cast<std::size_t>(idx)];
    if (owner != 0 && owner != pid) {
        code = "OCCUPIED";
        return false;
    }
    int oldSlot = piece->placed;
    int oldRot = piece->rot;
    board.attach(pid, row, col);
    piece->rot = rot;
    if (piece->locked == 0 && piece->isCorrect()) {
        piece->locked = 1;
    }
    journal.recordPlace(pid, oldSlot, oldRot);
    return true;
}

bool doRotate(Board &board, History &journal, int pid, int delta, std::string &code) {
    Piece *piece = board.getPiece(pid);
    if (piece == NULL) {
        code = "UNKNOWN_ID";
        return false;
    }
    int oldRot = piece->rot;
    int next = (oldRot + delta) % 360;
    if (next < 0) {
        next += 360;
    }
    piece->rot = next;
    if (piece->locked == 0 && piece->isCorrect()) {
        piece->locked = 1;
    }
    journal.recordRotate(pid, oldRot);
    return true;
}

bool doHint(Board &board, History &journal, int pid, int &flag, std::string &code) {
    Piece *piece = board.getPiece(pid);
    if (piece == NULL) {
        code = "UNKNOWN_ID";
        return false;
    }
    flag = piece->isCorrect() ? 1 : 0;
    journal.recordHint(pid);
    return true;
}

void reversePlace(Board &board, const HistoryEntry &entry) {
    Piece *piece = board.getPiece(entry.pid);
    if (piece == NULL) {
        return;
    }
    if (piece->placed >= 0) {
        board.slots[static_cast<std::size_t>(piece->placed)] = 0;
    }
    piece->placed = entry.slot;
    piece->rot = entry.rot;
    if (entry.slot >= 0) {
        board.slots[static_cast<std::size_t>(entry.slot)] = entry.pid;
    }
    recomputeLock(*piece);
}

void reverseRotate(Board &board, const HistoryEntry &entry) {
    Piece *piece = board.getPiece(entry.pid);
    if (piece == NULL) {
        return;
    }
    piece->rot = entry.rot;
    recomputeLock(*piece);
}

}  // namespace jigsaw
