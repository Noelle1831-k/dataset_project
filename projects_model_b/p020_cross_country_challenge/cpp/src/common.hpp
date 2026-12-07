#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, Dup, NotFound, Empty, Limit };

struct Line {
  std::string verb;
  std::vector<std::string> args;
};

struct Vehicle {
  std::string vid;
  std::string cls;
  int power = 0;
  int grip = 0;
  int durability = 0;
};

struct RunRecord {
  std::string vid;
  std::string stage;
  i64 time = 0;
  i64 seq = 0;
};

struct Snapshot {
  std::unordered_map<std::string, Vehicle> vehicles;
  std::vector<RunRecord> results;
  i64 seq = 0;
};

struct Stats {
  i64 results = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 p90 = 0;
  i64 spread = 0;
  i64 outliers = 0;
};

using Lines = std::vector<std::string>;

std::string status_text(Status status);
std::string upper(std::string text);
std::string lower(std::string text);
std::vector<std::string> split_tokens(const std::string& raw);
bool parse_line(const std::string& raw, Line& out);
bool valid_id(const std::string& text);
bool parse_int(const std::string& text, i64 low, i64 high, i64& out);
Status check_arity(const Line& line, std::size_t expected);

bool known_class(const std::string& cls);
bool known_stage(const std::string& stage);
const std::vector<std::string>& stage_order();
int clamp_attr(int value);
bool build_vehicle(const std::string& vid, const std::string& cls, int power,
                   int grip, int durability, Vehicle& out);
bool effective_stats(const Vehicle& vehicle, const std::string& stage, int& power,
                     int& grip);
i64 race_time(const Vehicle& vehicle, const std::string& stage);
std::string render_vehicle(const Vehicle& vehicle);

class Registry {
 public:
  std::unordered_map<std::string, Vehicle> vehicles;
  std::vector<RunRecord> results;
  i64 seq = 0;

  std::size_t size() const;
  bool at_limit() const;
  bool result_limit() const;
  const Vehicle* find(const std::string& vid) const;
  void add(const Vehicle& vehicle);
  void retune(const std::string& vid, int power, int grip);
  i64 next_seq();
  void add_result(const std::string& vid, const std::string& stage, i64 time);
  bool best_time(const std::string& vid, const std::string& stage, i64& out) const;
  std::vector<std::string> rig_stages(const std::string& vid) const;
  Snapshot snapshot() const;
  void restore(const Snapshot& snapshot);
};

class Journal {
 public:
  explicit Journal(std::size_t capacity = 400);

  std::size_t size() const;
  void record(const std::string& label, const Snapshot& snapshot);
  int revert(Registry& repo, i64 count, bool& empty);
  std::string last_label() const;

 private:
  struct Entry {
    std::string label;
    Snapshot snapshot;
  };

  std::size_t capacity_;
  std::deque<Entry> entries_;
};

class OperationEngine {
 public:
  OperationEngine(Registry& repo, Journal& journal);

  Lines apply_register(const Line& line);
  Lines apply_tune(const Line& line);
  Lines apply_run(const Line& line);
  Lines apply_rollback(const Line& line);

 private:
  Registry& repo_;
  Journal& journal_;
};

std::vector<const RunRecord*> leaderboard(const std::vector<RunRecord>& results,
                                          const std::string& stage, i64 top_k);
std::vector<const RunRecord*> filter_results(
    const std::vector<RunRecord>& results,
    const std::unordered_map<std::string, Vehicle>& vehicles, const std::string& cls,
    i64 max_time);
std::vector<const RunRecord*> best_by_stage(const std::vector<RunRecord>& results);
std::vector<const RunRecord*> scan_rig(const std::vector<RunRecord>& results,
                                       const std::string& vid);

bool summarize(const std::vector<RunRecord>& results, Stats& out);
std::string render_stats(const Stats& stats, std::size_t rig_count);

}  // namespace engine
