#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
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
using std::map;
using std::string;
using std::vector;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Failure {
  string code;
};

constexpr int kMaxTokens = 14;
constexpr i64 kMaxCents = 100000000LL;
constexpr i64 kMaxDay = 100000LL;

struct Account {
  string id;
  string name;
  string type;
  i64 open = 0;
};

struct Budget {
  string cat;
  i64 limit = 0;
};

struct Entry {
  string id;
  string acct;
  string kind;
  string cat;
  i64 amt = 0;
  i64 day = 0;
};

struct Goal {
  string id;
  string name;
  i64 target = 0;
  i64 by = 0;
  i64 funded = 0;
};

Account make_account(const string &id, const string &name, const string &type, i64 open);
Budget make_budget(const string &cat, i64 limit);
Entry make_entry(const string &id, const string &acct, const string &kind,
                 const string &cat, i64 amt, i64 day);
Goal make_goal(const string &id, const string &name, i64 target, i64 by);
string goal_status(const Goal &goal);
i64 util_bp(i64 part, i64 whole);
i64 signed_bp(i64 value, i64 base);
i64 clamp_top(i64 requested, i64 available);

bool tokenize(const string &line, vector<string> &tokens);
string command_of(const vector<string> &tokens);
map<string, string> parse_pairs(const vector<string> &tokens, const vector<string> &allowed);
void require_keys(const map<string, string> &pairs, const vector<string> &keys);
i64 decode_int(const string &text, i64 low, i64 high);
string decode_name(const string &text);
string decode_choice(const string &text, const vector<string> &options);

struct Snapshot {
  bool existed = false;
  Account account{};
  Budget budget{};
  Entry entry{};
  Goal goal{};
};

Snapshot snap(const Account &value);
Snapshot snap(const Budget &value);
Snapshot snap(const Entry &value);
Snapshot snap(const Goal &value);
Snapshot absent();

struct Record {
  string collection;
  string key;
  Snapshot before;
};

class Registry {
 public:
  std::unordered_map<string, Account> accounts;
  std::unordered_map<string, Budget> budgets;
  std::unordered_map<string, Entry> entries;
  std::unordered_map<string, Goal> goals;

  void add_account(const Account &value);
  void put_budget(const Budget &value);
  void add_entry(const Entry &value);
  void add_goal(const Goal &value);
  const Account *find_account(const string &id) const;
  const Budget *find_budget(const string &cat) const;
  const Entry *find_entry(const string &id) const;
  const Goal *find_goal(const string &id) const;
  const Account &account(const string &id) const;
  Goal &goal(const string &id);
  i64 category_spend(const string &cat) const;
  void drop(const string &collection, const string &key);
  void restore(const Record &record);
};

class Journal {
 public:
  void record(const string &collection, const string &key, const Snapshot &before);
  i64 depth() const;
  i64 rollback(i64 requested, Registry &registry);

 private:
  vector<Record> records_;
};

class OperationEngine {
 public:
  OperationEngine(Registry &registry, Journal &journal);
  vector<string> apply(const string &command, const vector<string> &tokens);
  vector<string> check_budget(const string &cat);
  Registry &registry();

 private:
  vector<string> do_account(const vector<string> &tokens);
  vector<string> do_budget(const vector<string> &tokens);
  vector<string> do_entry(const vector<string> &tokens);
  vector<string> do_goal(const vector<string> &tokens);
  vector<string> do_fund(const vector<string> &tokens);
  vector<string> do_remove(const vector<string> &tokens);
  vector<string> do_rollback(const vector<string> &tokens);

  Registry &registry_;
  Journal &journal_;
};

struct Period {
  string mode;
  i64 lo = 0;
  i64 hi = 0;
  i64 n = 0;
};

struct Row {
  string key;
  i64 value = 0;
};

Period parse_period(const string &text);
vector<Entry> select_entries(const std::unordered_map<string, Entry> &entries,
                             const Period &spec);
vector<Row> spend_rows(const std::unordered_map<string, Entry> &entries);
vector<Row> util_rows(const Registry &registry);
vector<Row> funded_rows(const Registry &registry);
vector<Row> top_k(vector<Row> rows, i64 requested);

struct Summary {
  string label;
  i64 count = 0;
  i64 income = 0;
  i64 expense = 0;
  i64 net = 0;
  i64 savings_bp = 0;
  i64 avg = 0;
  i64 median = 0;
  i64 p90 = 0;
};

i64 median_of(vector<i64> values);
i64 percentile90_of(vector<i64> values);
Summary summarize(const vector<Entry> &entries, const string &label);
string format_report(const Summary &summary);
vector<string> format_leaderboard(const string &metric, const vector<Row> &rows,
                                 const string &unit);
}  // namespace engine

#endif
