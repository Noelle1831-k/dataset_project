#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Status Registry::add(const Piece &piece) {
    if (byId.count(piece.id) != 0) {
        return Status::DuplicateId;
    }
    const i64 slot = piece.row * 50 + piece.col;
    if (slotToId.count(slot) != 0) {
        return Status::SlotTaken;
    }
    byId[piece.id] = piece;
    slotToId[slot] = piece.id;
    if (piece.placed) {
        placedCount += 1;
    }
    return Status::Ok;
}

Piece *Registry::get(i64 id) {
    auto found = byId.find(id);
    return found == byId.end() ? nullptr : &found->second;
}

const Piece *Registry::get(i64 id) const {
    auto found = byId.find(id);
    return found == byId.end() ? nullptr : &found->second;
}

Piece *Registry::at(i64 row, i64 col) {
    const i64 slot = row * 50 + col;
    auto found = slotToId.find(slot);
    if (found == slotToId.end()) {
        return nullptr;
    }
    return get(found->second);
}

const Piece *Registry::at(i64 row, i64 col) const {
    const i64 slot = row * 50 + col;
    auto found = slotToId.find(slot);
    if (found == slotToId.end()) {
        return nullptr;
    }
    return get(found->second);
}

vector<Piece *> Registry::pieces() {
    vector<Piece *> result;
    for (auto &pair : byId) {
        result.push_back(&pair.second);
    }
    return result;
}

vector<const Piece *> Registry::pieces() const {
    vector<const Piece *> result;
    for (const auto &pair : byId) {
        result.push_back(&pair.second);
    }
    return result;
}

void Registry::mark(Piece &piece, bool flag) {
    if (piece.placed != flag) {
        placedCount += flag ? 1 : -1;
    }
    piece.placed = flag;
}

void Registry::recount() {
    placedCount = 0;
    for (const auto &pair : byId) {
        if (pair.second.placed) {
            placedCount += 1;
        }
    }
}

Counters Registry::counters() const {
    Counters counts;
    counts.pieces = static_cast<i64>(byId.size());
    counts.placed = placedCount;
    counts.idle = counts.pieces - counts.placed;
    return counts;
}

} // namespace engine
