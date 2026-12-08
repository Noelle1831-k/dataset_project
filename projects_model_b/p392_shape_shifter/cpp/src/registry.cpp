#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::clear() {
  items_.clear();
}

size_t Registry::size() const {
  return items_.size();
}

bool Registry::contains(const string &ident) const {
  return items_.find(ident) != items_.end();
}

const Piece &Registry::get(const string &ident) const {
  auto found = items_.find(ident);
  if (found == items_.end()) throw ProtocolError("ID");
  return found->second;
}

void Registry::add(const Piece &piece) {
  if (contains(piece.id)) throw ProtocolError("DUP");
  items_[piece.id] = piece;
}

void Registry::replace(const Piece &piece) {
  auto found = items_.find(piece.id);
  if (found == items_.end()) throw ProtocolError("NOT_FOUND");
  found->second = piece;
}

Piece Registry::remove(const string &ident) {
  auto found = items_.find(ident);
  if (found == items_.end()) throw ProtocolError("NOT_FOUND");
  Piece piece = found->second;
  items_.erase(found);
  return piece;
}

const Piece *Registry::owner_at(int x, int y, const string *ignore) const {
  for (const auto &entry : items_) {
    const Piece &piece = entry.second;
    if (ignore != nullptr && piece.id == *ignore) continue;
    if (piece.x == x && piece.y == y) return &piece;
  }
  return nullptr;
}

vector<Piece> Registry::ordered() const {
  vector<Piece> pieces;
  for (const auto &entry : items_) pieces.push_back(entry.second);
  return pieces;
}

Registry Registry::clone() const {
  return *this;
}
