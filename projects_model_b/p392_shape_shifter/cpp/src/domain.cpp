#include "common.hpp"

using namespace std;
using namespace engine;

Piece Piece::clone() const {
  return {id, shape, x, y, rot};
}

Puzzle::Puzzle() : rows_(0), cols_(0), slots_(0) {}

Puzzle::Puzzle(int rows, int cols, const vector<Cell> &cells)
    : rows_(rows), cols_(cols), slots_(0) {
  if (rows < 1 || cols < 1 || rows > MAX_ROWS || cols > MAX_COLS) throw ProtocolError("ARG");
  if (static_cast<int>(cells.size()) != rows * cols) throw ProtocolError("ARG");
  slot_shape_.assign(rows * cols, "");
  slot_rot_.assign(rows * cols, 0);
  for (size_t idx = 0; idx < cells.size(); ++idx) {
    if (cells[idx].empty) continue;
    if (cells[idx].rot < 0 || cells[idx].rot > 3) throw ProtocolError("PATTERN");
    slot_shape_[idx] = cells[idx].shape;
    slot_rot_[idx] = cells[idx].rot;
    ++slots_;
  }
}

optional<pair<string, int>> Puzzle::target_at(int x, int y) const {
  if (x < 0 || y < 0 || x >= cols_ || y >= rows_) return nullopt;
  size_t idx = static_cast<size_t>(y * cols_ + x);
  if (slot_shape_[idx].empty()) return nullopt;
  return make_pair(slot_shape_[idx], slot_rot_[idx]);
}

Puzzle Puzzle::clone() const {
  Puzzle copy;
  copy.rows_ = rows_;
  copy.cols_ = cols_;
  copy.slots_ = slots_;
  copy.slot_shape_ = slot_shape_;
  copy.slot_rot_ = slot_rot_;
  return copy;
}

int engine::capacity(const Puzzle &puzzle) {
  return puzzle.rows() * puzzle.cols() + 8;
}

bool engine::valid_id(const string &ident) {
  if (ident.empty() || ident.size() > 12) return false;
  for (char ch : ident) {
    if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') return false;
  }
  return true;
}

Piece engine::build_piece(const string &ident, const string &shape,
                          int x, int y, int rot, const Puzzle &puzzle) {
  if (!valid_id(ident)) throw ProtocolError("ID");
  if (shape != "SQUARE" && shape != "TRIANGLE" && shape != "CIRCLE") {
    throw ProtocolError("SHAPE");
  }
  if (x < 0 || x >= puzzle.cols() || y < 0 || y >= puzzle.rows()) {
    throw ProtocolError("BOUNDS");
  }
  if (rot < 0 || rot > 3) throw ProtocolError("ARG");
  return {ident, shape, x, y, rot};
}

Fit engine::classify(const Piece &piece, const Puzzle &puzzle) {
  optional<pair<string, int>> target = puzzle.target_at(piece.x, piece.y);
  if (!target.has_value()) return {0, "OFF"};
  if (target->first != piece.shape) return {0, "MISMATCH"};
  if (target->second == piece.rot) return {EXACT_POINTS, "EXACT"};
  return {PARTIAL_POINTS, "PARTIAL"};
}

string engine::board_state(int piece_count, int exact, int slots) {
  if (piece_count == 0) return "EMPTY";
  if (exact == slots && piece_count == slots) return "SOLVED";
  return "ACTIVE";
}
