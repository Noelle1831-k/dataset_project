#ifndef SCHEDULEPLUS_COMMON_HPP
#define SCHEDULEPLUS_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Syntax, Unknown, Duplicate, Range };

struct Failure {
  Status code;
};

const char *code_text(Status value);

enum class Flow { Pending, Active, Done };

struct Task {
  std::string id;
  std::string title;
  std::string tag;
  int dur = 0;
  int pri = 0;
  int start = 0;
  int progress = 0;

  Flow flow_state() const;
  std::string flow_name() const;
  std::string render() const;
};

struct PairMap {
  std::vector<std::pair<std::string, std::string>> items;

  bool has(const std::string &key) const;
  std::string get(const std::string &key) const;
  void put(const std::string &key, const std::string &value);
};

struct Frame {
  bool blank = true;
  std::string command;
  std::vector<std::string> tokens;
};

Frame lex_decode(const std::string &line);
i64 lex_integer(const std::string &raw, int low, int high);
PairMap lex_pairs(const std::vector<std::string> &tokens, const std::set<std::string> &allowed);
bool lex_id(const std::string &value);
bool lex_label(const std::string &value, std::size_t limit);

struct Registry {
  std::map<std::string, Task> items;

  void insert(const Task &task);
  const Task *get(const std::string &id) const;
  bool has(const std::string &id) const;
  void remove(const std::string &id);
  std::size_t count() const;
  std::vector<Task> all() const;
  std::vector<Task> ranked() const;
  std::map<std::string, Task> export_state() const;
  void load_state(const std::map<std::string, Task> &state);
  void totals(int &planned, int &span) const;
};

struct Snapshot {
  int seq = 0;
  std::string kind = "INIT";
  std::map<std::string, Task> state;
};

struct Journal {
  std::vector<Snapshot> entries;
  int sequence = 0;

  Journal();
  int record(const std::string &kind, const Registry &registry);
  int depth() const;
  int rollback(int steps, Registry &registry);
};

struct Operations {
  Registry &registry;
  Journal &journal;

  Operations(Registry &target, Journal &log) : registry(target), journal(log) {}

  std::vector<std::string> add(const PairMap &pairs);
  std::vector<std::string> update(const PairMap &pairs);
  std::vector<std::string> remove(const PairMap &pairs);
  std::vector<std::string> inspect(const PairMap &pairs);
  std::vector<std::string> rollback(const PairMap &pairs);
};

std::vector<std::string> srch_filter(const Registry &registry, const PairMap &pairs);
std::vector<std::string> srch_plan(const Registry &registry);

int met_mean(const std::vector<int> &values);
int met_median(const std::vector<int> &values);
int met_percentile90(const std::vector<int> &values);
std::vector<std::string> met_report(const Registry &registry);

}  // namespace engine

#endif
