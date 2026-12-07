#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr size_t kMaxPieces = 1000;
}

void Registry::reset(int next_rows, int next_cols) {
    rows = next_rows;
    cols = next_cols;
    items.clear();
    id_index.clear();
    cells.clear();
}

void Registry::add(const Piece &piece) {
    if (id_index.count(piece.id) != 0 || items.size() >= kMaxPieces) {
        throw InputError(id_index.count(piece.id) != 0 ? "DUP_ID" : "CAPACITY");
    }
    id_index.emplace(piece.id, items.size());
    items.push_back(piece);
}

Piece *Registry::find(const string &id) {
    const auto found = id_index.find(id);
    return found == id_index.end() ? nullptr : &items[found->second];
}

const Piece *Registry::find(const string &id) const {
    const auto found = id_index.find(id);
    return found == id_index.end() ? nullptr : &items[found->second];
}

vector<Piece> &Registry::all() {
    return items;
}

const vector<Piece> &Registry::all() const {
    return items;
}

bool Registry::cell_owner(int x, int y, string &owner) const {
    const auto found = cells.find({x, y});
    if (found == cells.end()) {
        return false;
    }
    owner = found->second;
    return true;
}

void Registry::reserve(Piece &piece) {
    if (cells.count({piece.x, piece.y}) != 0) {
        throw InputError("OCCUPIED");
    }
    piece.status = Status::Played;
    cells.emplace(make_pair(piece.x, piece.y), piece.id);
}

void Registry::release(Piece &piece) {
    const auto found = cells.find({piece.x, piece.y});
    if (found != cells.end() && found->second == piece.id) {
        cells.erase(found);
    }
    piece.status = Status::Staged;
    piece.played_tick = 0;
}

size_t Registry::status_count(Status status) const {
    size_t count = 0;
    for (const Piece &piece : items) {
        if (piece.status == status) {
            ++count;
        }
    }
    return count;
}

size_t Registry::played_count() const {
    return cells.size();
}
