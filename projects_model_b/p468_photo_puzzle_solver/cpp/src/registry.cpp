#include "common.hpp"
using namespace std;
using namespace engine;

Piece *Registry::find(const string &id) {
    auto it = pieces.find(id);
    return it == pieces.end() ? nullptr : &it->second;
}

const Piece *Registry::find(const string &id) const {
    auto it = pieces.find(id);
    return it == pieces.end() ? nullptr : &it->second;
}

Piece *Registry::occupant(int slot) {
    auto it = bySlot.find(slot);
    if (it == bySlot.end()) return nullptr;
    return find(it->second);
}

void Registry::add(const Piece &piece) {
    pieces[piece.id] = piece;
    if (piece.slot > 0) bySlot[piece.slot] = piece.id;
}

void Registry::place(Piece &piece, int slot, int rot) {
    auto held = bySlot.find(piece.slot);
    if (held != bySlot.end() && held->second == piece.id) bySlot.erase(held);
    piece.slot = slot;
    piece.rot = rot;
    piece.moves += 1;
    bySlot[slot] = piece.id;
}

vector<Piece> Registry::snapshot() const {
    vector<Piece> saved;
    saved.reserve(pieces.size());
    for (const auto &entry : pieces) saved.push_back(entry.second);
    return saved;
}

void Registry::restore(const vector<Piece> &saved) {
    pieces.clear();
    bySlot.clear();
    for (const Piece &piece : saved) {
        pieces[piece.id] = piece;
        if (piece.slot > 0) bySlot[piece.slot] = piece.id;
    }
}

int Registry::size() const {
    return static_cast<int>(pieces.size());
}
