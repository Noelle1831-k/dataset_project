#ifndef SHAPE_SHIFTER_COMMON_HPP
#define SHAPE_SHIFTER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
constexpr int MAX_ROWS = 6;
constexpr int MAX_COLS = 6;
constexpr int MAX_HISTORY = 32;
constexpr int EXACT_POINTS = 100;
constexpr int PARTIAL_POINTS = 45;

enum class Status { Ok, BadArg, NotFound, Empty };

class ProtocolError : public std::runtime_error {
 public:
  explicit ProtocolError(const std::string &code)
      : std::runtime_error(code), code(code) {}
  std::string code;
};

struct Cell {
  std::string shape;
  int rot;
  bool empty;
};

struct Piece {
  std::string id;
  std::string shape;
  int x;
  int y;
  int rot;
  Piece clone() const;
};

class Puzzle {
 public:
  Puzzle();
  Puzzle(int rows, int cols, const std::vector<Cell> &cells);
  std::optional<std::pair<std::string, int>> target_at(int x, int y) const;
  Puzzle clone() const;
  int rows() const { return rows_; }
  int cols() const { return cols_; }
  int slots() const { return slots_; }

 private:
  int rows_;
  int cols_;
  int slots_;
  std::vector<std::string> slot_shape_;
  std::vector<int> slot_rot_;
};

class Registry {
 public:
  void clear();
  std::size_t size() const;
  bool contains(const std::string &ident) const;
  const Piece &get(const std::string &ident) const;
  void add(const Piece &piece);
  void replace(const Piece &piece);
  Piece remove(const std::string &ident);
  const Piece *owner_at(int x, int y, const std::string *ignore = nullptr) const;
  std::vector<Piece> ordered() const;
  Registry clone() const;

 private:
  std::map<std::string, Piece> items_;
};

struct Snapshot {
  Puzzle puzzle;
  Registry registry;
  bool initialized;
};

class JournalLog {
 public:
  void reset();
  std::size_t count() const;
  void capture(const Snapshot &snapshot);
  Snapshot undo(int steps);
 private:
  std::vector<Snapshot> frames_;
};

struct Fit {
  int points;
  std::string label;
};

struct FitRecord {
  Piece piece;
  int points;
  std::string label;
};

struct Summary {
  std::string state;
  int exact;
  int partial;
  int mismatch;
  int off;
  int slots;
  int pieces;
  int score;
  int fit_bp;
  int mean;
  int median;
  int p90;
  int outliers;
};

class Engine {
 public:
  Engine();
  Puzzle initialize(int rows, int cols, const std::vector<Cell> &cells);
  Piece place(const std::string &ident, const std::string &shape, int x, int y, int rot);
  Piece shift(const std::string &ident, int x, int y, int rot);
  Piece remove(const std::string &ident);
  int undo(int steps);
  const Registry &registry() const { return registry_; }
  const Puzzle &puzzle() const { return puzzle_; }
  void require_board() const;
  std::string alert(int fit_bp) const;

 private:
  Snapshot snapshot() const;
  void restore(const Snapshot &frame);
  void capture_history();
  bool initialized_;
  Puzzle puzzle_;
  Registry registry_;
  JournalLog journal_;
};

struct LexedLine {
  std::string command;
  std::vector<std::string> tokens;
};

LexedLine split_line(const std::string &line);
std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &tokens);
void check_keys(const std::map<std::string, std::string> &pairs,
                const std::vector<std::string> &required,
                const std::vector<std::string> &optional = {});
int parse_int(const std::string &raw, int low, int high);
std::string parse_shape(const std::string &raw);
std::vector<Cell> decode_pattern(const std::string &raw, int rows, int cols);
int capacity(const Puzzle &puzzle);
bool valid_id(const std::string &ident);
Piece build_piece(const std::string &ident, const std::string &shape,
                  int x, int y, int rot, const Puzzle &puzzle);
Fit classify(const Piece &piece, const Puzzle &puzzle);
std::string board_state(int piece_count, int exact, int slots);

std::vector<FitRecord> scan_records(const Registry &registry, const Puzzle &puzzle);
std::vector<FitRecord> filter_records(const std::vector<FitRecord> &records,
                                      const std::string *shape,
                                      const std::string *status);
std::vector<FitRecord> sort_records(std::vector<FitRecord> records,
                                    const std::string &mode);
std::vector<FitRecord> top_k(const std::vector<FitRecord> &records, int limit);
Summary evaluate_metrics(const std::vector<FitRecord> &records, int pieces, int slots);
std::string render_score(const Summary &summary, const std::string &alert);
std::vector<std::string> render_list(const std::vector<FitRecord> &records, std::size_t total);

}  // namespace engine

#endif
