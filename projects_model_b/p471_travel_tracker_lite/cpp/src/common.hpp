#pragma once

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Problem {
  std::string code;
  explicit Problem(const std::string &value) : code(value) {}
};

extern const i64 SCORE_CAP;
extern const i64 SCORE_UNIT;
extern const i64 DAYS_MIN;
extern const i64 DAYS_MAX;
extern const i64 BUDGET_MIN;
extern const i64 BUDGET_MAX;
extern const i64 ID_MIN;
extern const i64 ID_MAX;
extern const i64 DEST_MIN;
extern const i64 DEST_MAX;
extern const std::string MODE_PAST;
extern const std::string MODE_PLANNED;

struct Trip {
  std::string tripId;
  std::string dest;
  i64 days = 0;
  i64 budget = 0;
  std::string mode;
  i64 score = 0;
  Trip() = default;
  Trip(const std::string &id, const std::string &place, i64 dayCount, i64 money,
       const std::string &kind);
  Trip clone() const;
  i64 dailyCost() const;
};

struct Registry {
  std::map<std::string, Trip> trips;
  bool add(const Trip &trip);
  void put(const Trip &trip);
  bool has(const std::string &id) const;
  Trip *find(const std::string &id);
  bool remove(const std::string &id);
  std::vector<Trip> all() const;
  std::size_t size() const;
  i64 countMode(const std::string &mode) const;
  std::pair<i64, i64> totals() const;
};

struct Entry {
  std::string tripId;
  bool present = false;
  Trip before;
};

class Journal {
 public:
  static const std::size_t LIMIT = 64;
  void record(const std::string &id, bool present, const Trip &before);
  std::size_t size() const;
  i64 rollback(i64 count, Registry &registry);

 private:
  std::deque<Entry> entries;
};

class OperationEngine {
 public:
  OperationEngine(Registry &store, Journal &log) : registry(store), journal(log) {}
  Trip registerTrip(const std::string &id, const std::string &dest, i64 days,
                    i64 budget, const std::string &mode);
  Trip updateTrip(const std::string &id, i64 days, i64 budget);
  Trip removeTrip(const std::string &id);
  i64 rollback(i64 count);

 private:
  Registry &registry;
  Journal &journal;
};

struct FilterSpec {
  bool hasMode = false;
  std::string mode;
  bool hasMinDays = false;
  i64 minDays = 0;
  bool hasMaxDays = false;
  i64 maxDays = 0;
  bool hasMinScore = false;
  i64 minScore = 0;
};

struct Result {
  Status status = Status::Ok;
  std::vector<std::string> lines;
  bool stop = false;
};

extern const std::vector<std::string> COMMANDS;
extern const std::vector<std::string> FILTER_KEYS;
extern const std::vector<std::string> SORT_KEYS;
extern const std::vector<std::string> ORDERS;

std::vector<std::string> splitLine(const std::string &line);
std::string commandOf(const std::vector<std::string> &tokens);
std::map<std::string, std::string> parsePairs(const std::vector<std::string> &tokens,
                                              const std::vector<std::string> &allowed);
i64 decodeInt(const std::string &text, i64 low, i64 high);
std::string decodeWord(const std::string &text, std::size_t low, std::size_t high);
std::string decodeChoice(const std::string &text, const std::vector<std::string> &choices);
std::string requireKey(const std::map<std::string, std::string> &pairs, const std::string &key);

i64 computeScore(i64 budget, i64 days);
Trip buildTrip(const std::string &id, const std::string &dest, i64 days, i64 budget,
               const std::string &mode);
std::string parseMode(const std::string &text);

bool matches(const Trip &trip, const FilterSpec &spec);
std::vector<Trip> select(const Registry &registry, const FilterSpec &spec,
                         const std::string &sortKey, bool descending, i64 limit);
std::vector<Trip> leaderboard(const Registry &registry, i64 top);

struct Stats {
  i64 count = 0;
  i64 planned = 0;
  i64 past = 0;
  i64 daysTotal = 0;
  i64 budgetTotal = 0;
  i64 scoreMean = 0;
  i64 scoreMedian = 0;
  i64 scoreP90 = 0;
  i64 scoreMax = 0;
  i64 scoreMin = 0;
};

i64 percentile(const std::vector<i64> &values, i64 pct);
Stats summarize(const Registry &registry);
std::string renderReport(const Stats &stats);
std::string renderRow(const Trip &trip);

int runStream();
}  // namespace engine
