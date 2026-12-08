#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 kLimitMax = 1000000000LL;
enum class Status { Ok, BadArg, NotFound, Empty };
struct Facility { std::string fid; std::string kind; i64 cost = 0; i64 appeal = 0; i64 capacity = 0; };
struct State { i64 budget = 0; i64 target = 0; i64 reputation = 0; i64 ticks = 0; i64 guests = 0; i64 revenue = 0; };
struct Snapshot { State state; std::vector<Facility> facilities; };
struct Parsed { bool ok = true; std::string cmd; std::map<std::string, std::string> args; std::string error; };
struct Result { std::vector<std::string> lines; std::string error; bool stop = false; };

struct Registry {
  std::vector<Facility> items;
  std::unordered_map<std::string, std::size_t> index;
  void clear();
  Facility *get(const std::string &fid);
  Facility *add(const Facility &facility);
  Facility *update(const std::string &fid, i64 appeal, i64 capacity);
  bool remove(const std::string &fid);
  const std::vector<Facility> &all() const;
  void restore(const std::vector<Facility> &facilities);
  std::size_t count() const;
};
class Journal {
  std::vector<Snapshot> snapshots_;
public:
  void reset(const Snapshot &snapshot);
  void record(const Snapshot &snapshot);
  std::size_t version() const;
  std::size_t historySize() const;
  bool canRollback(i64 steps) const;
  bool rollback(i64 steps, Snapshot &out);
};
class Operations {
public:
  State state;
  Registry registry;
  bool ready = false;
  Result init(const std::map<std::string, std::string> &args);
  Result build(const std::map<std::string, std::string> &args);
  Result update(const std::map<std::string, std::string> &args);
  Result remove(const std::map<std::string, std::string> &args);
  Result tick(const std::map<std::string, std::string> &args);
  Result rollback(Journal &journal, const std::map<std::string, std::string> &args);
};

Parsed parseLine(const std::string &line);
bool parseInt(const std::string &text, i64 low, i64 high, i64 &out, std::string &error);
bool parseId(const std::string &text, std::string &out, std::string &error);
bool parseKind(const std::string &text, std::string &out, std::string &error);
std::string requireKeys(const std::map<std::string, std::string> &args, std::initializer_list<const char *> keys);
std::string onlyKeys(const std::map<std::string, std::string> &args, std::initializer_list<const char *> keys);
Facility makeFacility(const std::string &fid, const std::string &kind, i64 cost, i64 appeal, i64 capacity);
std::string statusOf(const State &state);
Snapshot capture(const State &state, const Registry &registry);
std::pair<State, std::vector<Facility>> restore(const Snapshot &snapshot);
std::vector<Facility> select(const std::vector<Facility> &items, const std::string &kind, const std::string &sortKey, i64 limit);
std::vector<std::string> renderTop(const std::vector<Facility> &rows);
bool validKind(const std::string &kind);
bool validSort(const std::string &sortKey);
i64 mean(const std::vector<i64> &values);
i64 median(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, i64 percent);
i64 outliers(const std::vector<i64> &values);
std::string formatStats(const std::vector<Facility> &facilities);
}
#endif
