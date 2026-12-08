#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <algorithm>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

class LexError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

struct FieldMap {
  std::map<std::string, std::string> values;
  bool has(const std::string& key) const;
  const std::string* find(const std::string& key) const;
};

struct Driver {
  std::string ident;
  std::string car;
  i64 grip = 0;
  i64 power = 0;
  i64 style = 0;
  i64 runs = 0;
  i64 total = 0;
  i64 best = 0;
};

struct JournalEntry {
  std::string kind;
  std::string id;
  bool existed = false;
  Driver before;
};

struct Stats {
  i64 drivers = 0;
  i64 runs = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 p90 = 0;
  i64 max = 0;
};

struct Response {
  Status status = Status::Ok;
  bool stop = false;
  std::vector<std::string> lines;
  explicit Response(Status code = Status::Ok) : status(code) {}
};

namespace lexer {
std::vector<std::string> tokenize(const std::string& line);
std::string upper(std::string value);
bool isIdent(const std::string& value);
i64 parseInteger(const FieldMap& fields, const std::string& key, i64 low, i64 high);
FieldMap parseFields(const std::vector<std::string>& tokens, size_t start);
void requireKeys(const FieldMap& fields,
                 std::initializer_list<const char*> required,
                 std::initializer_list<const char*> optional = {});
}  // namespace lexer

namespace domain {
bool normalizeCar(const std::string& value, std::string& output);
bool normalizeTrack(const std::string& value, std::string& output);
Driver buildDriver(const std::string& ident, const std::string& car,
                   i64 grip, i64 power, i64 style);
i64 scoreRun(const Driver& driver, const std::string& track,
             i64 entry, i64 angle, i64 combo, i64 clean);
void applyRun(Driver& driver, i64 points);
}  // namespace domain

class Registry {
 public:
  void add(const Driver& driver);
  bool has(const std::string& ident) const;
  Driver* find(const std::string& ident);
  bool remove(const std::string& ident);
  void restore(const Driver& driver);
  std::vector<Driver> allDrivers() const;
  size_t count() const;
  i64 totalRuns() const;

 private:
  std::map<std::string, Driver> drivers_;
};

class Journal {
 public:
  explicit Journal(size_t limit = 128);
  void record(const std::string& kind, const std::string& id, const Driver* driver);
  bool pop(JournalEntry& output);
  size_t depth() const;
  std::string describeTop() const;

 private:
  std::deque<JournalEntry> entries_;
  size_t limit_;
};

class OperationEngine {
 public:
  OperationEngine(Registry& registry, Journal& journal);
  Response registerDriver(const FieldMap& fields);
  Response tune(const FieldMap& fields);
  Response run(const FieldMap& fields);
  Response undo();

 private:
  Registry& registry_;
  Journal& journal_;
};

class SearchEngine {
 public:
  static std::vector<Driver> rank(const std::vector<Driver>& drivers);
  static Response filter(const Registry& registry, const FieldMap& fields);
  static Response leaderboard(const Registry& registry, const FieldMap& fields);
};

class MetricsCalculator {
 public:
  static i64 percentile(const std::vector<i64>& sortedValues, i64 basis);
  static Stats evaluate(const std::vector<Driver>& drivers);
  static std::string formatStats(const Stats& stats);
  static std::string formatItem(const Driver& driver);
  static std::string formatRank(size_t position, const Driver& driver);
};
}  // namespace engine
