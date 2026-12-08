#include "common.hpp"

using namespace std;
using namespace engine;

Engine::Engine() : initialized_(false) {}

void Engine::require_board() const {
  if (!initialized_) throw ProtocolError("NO_PUZZLE");
}

Snapshot Engine::snapshot() const {
  return {puzzle_.clone(), registry_.clone(), initialized_};
}

void Engine::restore(const Snapshot &frame) {
  puzzle_ = frame.puzzle.clone();
  registry_ = frame.registry.clone();
  initialized_ = frame.initialized;
}

void Engine::capture_history() {
  journal_.capture(snapshot());
}

Puzzle Engine::initialize(int rows, int cols, const vector<Cell> &cells) {
  Puzzle next(rows, cols, cells);
  puzzle_ = next;
  registry_.clear();
  journal_.reset();
  initialized_ = true;
  return puzzle_;
}

Piece Engine::place(const string &ident, const string &shape, int x, int y, int rot) {
  require_board();
  Piece piece = build_piece(ident, shape, x, y, rot, puzzle_);
  if (registry_.size() >= static_cast<size_t>(capacity(puzzle_))) {
    throw ProtocolError("CAPACITY");
  }
  if (registry_.contains(ident)) throw ProtocolError("DUP");
  if (registry_.owner_at(x, y) != nullptr) throw ProtocolError("COLLISION");
  capture_history();
  registry_.add(piece);
  return piece;
}

Piece Engine::shift(const string &ident, int x, int y, int rot) {
  require_board();
  if (!registry_.contains(ident)) throw ProtocolError("NOT_FOUND");
  Piece piece = build_piece(ident, registry_.get(ident).shape, x, y, rot, puzzle_);
  if (registry_.owner_at(x, y, &ident) != nullptr) throw ProtocolError("COLLISION");
  capture_history();
  registry_.replace(piece);
  return piece;
}

Piece Engine::remove(const string &ident) {
  require_board();
  if (!registry_.contains(ident)) throw ProtocolError("NOT_FOUND");
  capture_history();
  return registry_.remove(ident);
}

int Engine::undo(int steps) {
  require_board();
  restore(journal_.undo(steps));
  return steps;
}

string Engine::alert(int fit_bp) const {
  if (registry_.size() >= static_cast<size_t>(capacity(puzzle_))) return "CAPACITY";
  if (registry_.size() > 0 && fit_bp < 2500) return "LOW_FIT";
  return "NONE";
}
