#include "app.hpp"

void Store::reset() {
    rows = 0;
    cols = 0;
    initialized = false;
    pieces.clear();
    slots.clear();
    history.clear();
}

int Store::capacity() const {
    return rows * cols;
}

int Store::slot_key(int row, int col) const {
    return row * 64 + col;
}

std::string Store::occupant(int row, int col) const {
    std::map<int, std::string>::const_iterator it = slots.find(slot_key(row, col));
    if (it == slots.end()) {
        return std::string();
    }
    return it->second;
}

bool Store::is_free(int row, int col) const {
    return slots.find(slot_key(row, col)) == slots.end();
}

bool Store::in_bounds(int row, int col) const {
    if (row < 0 || row >= rows) {
        return false;
    }
    return col >= 0 && col < cols;
}

void Store::attach(const Piece &piece) {
    pieces[piece.pid] = piece;
}

Piece Store::detach(const std::string &pid, bool &found) {
    Piece blank;
    std::map<std::string, Piece>::iterator it = pieces.find(pid);
    if (it == pieces.end()) {
        found = false;
        return blank;
    }
    found = true;
    Piece copy = it->second;
    if (copy.pr >= 0) {
        slots.erase(slot_key(copy.pr, copy.pc));
        copy.pr = -1;
        copy.pc = -1;
    }
    pieces.erase(it);
    return copy;
}

void Store::place_at(Piece &piece, int row, int col) {
    slots[slot_key(row, col)] = piece.pid;
    piece.pr = row;
    piece.pc = col;
}

void Store::unplace(Piece &piece) {
    if (piece.pr >= 0) {
        slots.erase(slot_key(piece.pr, piece.pc));
        piece.pr = -1;
        piece.pc = -1;
    }
}

void Store::restore_piece(const Piece &snap) {
    pieces[snap.pid] = snap;
    Piece &piece = pieces[snap.pid];
    if (snap.pr >= 0 && is_free(snap.pr, snap.pc)) {
        place_at(piece, snap.pr, snap.pc);
    }
}
