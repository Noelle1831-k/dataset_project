#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 LEVEL_MIN = 1;
constexpr i64 LEVEL_MAX = 5;
constexpr i64 VALUE_MIN = -9999;
constexpr i64 VALUE_MAX = 9999;
constexpr i64 TOP_MIN = 1;
constexpr i64 TOP_MAX = 256;
constexpr i64 STEP_MAX = 8;
constexpr i64 TARGET_BASE = 300;
constexpr i64 TARGET_PER_LEVEL = 100;
constexpr std::size_t MAX_ENTRIES = 256;
constexpr std::size_t MAX_RECORDS = 256;

enum class Status {
  Ok = 0,
  BadArg,
  NotFound,
  Empty,
  Syntax,
  Bounds,
  State,
  Full
};

struct ParsedLine {
  std::string command;
  std::unordered_map<std::string, std::string> params;
};

struct Entry {
  i64 ident = 0;
  i64 value = 0;
};

struct Snapshot {
  std::vector<Entry> entries;
  i64 next_id = 1;
  i64 passes = 0;
  std::string action;
};

struct StepReport {
  i64 n = 0;
  i64 passes = 0;
  i64 count = 0;
  i64 matched = 0;
  i64 sum = 0;
};

struct UndoReport {
  i64 n = 0;
  i64 count = 0;
  i64 passes = 0;
  i64 revision = 0;
};

struct SearchResult {
  std::vector<Entry> entries;
  i64 sum = 0;
  i64 top = 0;
};

struct Stats {
  i64 count = 0;
  i64 sum = 0;
  i64 min = 0;
  i64 max = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 p25 = 0;
  i64 p75 = 0;
  i64 outliers = 0;
  i64 matched = 0;
};

std::string status_code(Status status);
i64 target_for(i64 level);
std::string normalize_mode(const std::string& text);
i64 apply_rule(i64 value, i64 level, const std::string& mode);
i64 floor_div(i64 numerator, i64 denominator);

Status lex_parse_line(const std::string& text, bool& blank, ParsedLine& out);
Status lex_decode_int(const std::string& text, i64 low, i64 high, i64& out);
Status lex_require_params(const ParsedLine& line,
                          const std::vector<std::string>& allowed,
                          const std::vector<std::string>& required);
Status lex_text_param(const ParsedLine& line, const std::string& key,
                      const std::vector<std::string>& choices,
                      const std::string& fallback, std::string& out);
Status lex_optional_int(const ParsedLine& line, const std::string& key,
                        i64 low, i64 high, i64 fallback, i64& out);

class Registry {
 public:
  std::vector<Entry> items;
  std::unordered_map<i64, std::size_t> index;
  i64 next_id = 1;

  Registry() = default;
  void clear();
  Entry* add(i64 value);
  bool find(i64 ident, Entry& out) const;
  std::size_t count() const;
  i64 total() const;
  i64 value_count(i64 wanted) const;
  Snapshot snapshot(i64 passes, const std::string& action) const;
  void restore(const Snapshot& snapshot);
  std::vector<i64> values() const;
};

class Journal {
 public:
  std::vector<Snapshot> records;
  void clear();
  void push(Snapshot snapshot);
  bool pop(Snapshot& out);
  std::size_t count() const;
  std::string latest_action() const;
};

class Engine {
 public:
  Registry registry;
  Journal journal;
  bool initialized = false;
  i64 level = 0;
  std::string mode = "asc";
  i64 target = 0;
  i64 passes = 0;
  i64 revision = 0;

  Status init(i64 level_value, const std::string& mode_value);
  Status add(i64 value, Entry& created);
  Status step(i64 n, StepReport& report);
  Status undo(i64 n, UndoReport& report);
  bool alert_for(i64 matched, i64 count) const;

 private:
  void record(const std::string& action);
};

bool search_matches(const Entry& entry, i64 minimum, i64 maximum, const std::string& parity);
SearchResult search_filter(const std::vector<Entry>& entries, i64 minimum, i64 maximum,
                           const std::string& parity, const std::string& order, i64 top);

Stats calculate_metrics(const std::vector<i64>& values, i64 target);
std::string format_entry(const Entry& entry);
std::string format_filter(i64 count, i64 sum, i64 top);
std::string format_report(const Stats& stats, i64 target, i64 passes, i64 revision, bool alert);

}  // namespace engine
