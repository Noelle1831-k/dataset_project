#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Cell = std::pair<int, int>;

enum class StatusCode { Ok, BadArg, NotFound, Empty };

class InputError : public std::exception {
 public:
  std::string code;
  explicit InputError(std::string value) : code(std::move(value)) {}
  const char* what() const noexcept override { return code.c_str(); }
};

class DomainError : public std::exception {
 public:
  std::string detail;
  explicit DomainError(std::string value) : detail(std::move(value)) {}
  const char* what() const noexcept override { return detail.c_str(); }
};

struct Coord {
  int x = 0;
  int y = 0;
};

struct Level {
  std::string id;
  int w = 0;
  int h = 0;
  Coord start;
  Coord exit;
  std::set<Cell> walls;
  std::set<Cell> traps;
  std::set<Cell> stars;
  bool inside(Coord p) const;
  int starCount() const;
};

struct RunState {
  Level level;
  int runId = 0;
  Coord pos;
  std::string status = "ACTIVE";
  i64 ticks = 0;
  i64 moves = 0;
  std::set<Cell> collected;
  bool finalized = false;
};

struct Snapshot {
  Coord pos;
  std::string status;
  i64 ticks = 0;
  i64 moves = 0;
  std::set<Cell> collected;
  bool finalized = false;
};

struct Record {
  int run = 0;
  std::string id;
  i64 score = 0;
  i64 ticks = 0;
  i64 moves = 0;
  i64 stars = 0;
};

struct ScoreParts {
  i64 score = 0;
  i64 base = 0;
  i64 efficiency = 0;
  i64 completion = 0;
  i64 penalty = 0;
};

std::string trimText(const std::string& raw);
std::string coordText(Coord p);
Cell cellOf(Coord p);
bool tokenize(const std::string& raw, std::string& command,
              std::map<std::string, std::string>& options);
void requireKeys(const std::map<std::string, std::string>& options,
                 const std::vector<std::string>& required,
                 const std::vector<std::string>& allowed);
i64 parseUint(const std::string& text, i64 low, i64 high, const std::string& name);
Coord parseCoord(const std::string& text);
std::vector<Coord> parseCoordList(const std::string& text);

Level buildLevel(const std::string& id, int w, int h, Coord start, Coord exit,
                 const std::vector<Coord>& walls, const std::vector<Coord>& traps,
                 const std::vector<Coord>& stars);
RunState newRun(const Level& level, int runId);
Snapshot capture(const RunState& run);
void restore(RunState& run, const Snapshot& snap);

struct Registry {
  int nextRun = 1;
  bool hasCurrent = false;
  RunState current;
  std::vector<Record> records;
  std::unordered_map<std::string, Level> levels;
  i64 starts = 0;
  i64 abandoned = 0;
  i64 clears = 0;
  i64 traps = 0;
  RunState& start(const Level& level);
  RunState* currentPtr();
  void finalize(RunState& run, i64 score);
  void revoke(int runId);
};

struct Journal {
  size_t capacity = 64;
  std::deque<Snapshot> entries;
  void reset();
  void record(const std::string& label, const RunState& run);
  size_t size() const;
  int undo(RunState& run, int requested);
};

struct Engine {
  Registry registry;
  Journal journal;
  bool execute(const std::string& command,
               const std::map<std::string, std::string>& options,
               std::vector<std::string>& lines);
 private:
  void handleInit(const std::map<std::string, std::string>& options,
                  std::vector<std::string>& lines);
  void handleMove(const std::map<std::string, std::string>& options,
                  std::vector<std::string>& lines);
  void handleUndo(const std::map<std::string, std::string>& options,
                  std::vector<std::string>& lines);
  void handleStatus(const std::map<std::string, std::string>& options,
                    std::vector<std::string>& lines);
  void handleScore(const std::map<std::string, std::string>& options,
                   std::vector<std::string>& lines);
  void handleLeaderboard(const std::map<std::string, std::string>& options,
                         std::vector<std::string>& lines);
  void handleExit(const std::map<std::string, std::string>& options,
                  std::vector<std::string>& lines);
};

bool passesFilter(const Record& row, i64 minimum, i64 maximum);
std::vector<Record> filterAndRank(std::vector<Record> records, int top,
                                  i64 minimum, i64 maximum);
std::vector<std::string> scanLevels(const std::unordered_map<std::string, Level>& levels,
                                    int minimumStars);

ScoreParts scoreParts(const RunState& run);
i64 medianInt(const std::vector<i64>& values);
i64 percentileInt(const std::vector<i64>& values, int percent);
std::string formatRow(int rank, const Record& row);

int runStream(std::istream& stream);

}  // namespace engine
