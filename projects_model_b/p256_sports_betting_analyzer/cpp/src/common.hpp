#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

class ProtocolError : public std::runtime_error {
 public:
  explicit ProtocolError(const std::string &value)
      : std::runtime_error(value), code(value) {}
  std::string code;
};

using Tokens = std::map<std::string, std::string>;

struct Match {
  std::string id;
  std::string league;
  std::string home;
  std::string away;
  i64 home_rating = 0;
  i64 away_rating = 0;
  i64 odds_home = 0;
  i64 odds_draw = 0;
  i64 odds_away = 0;
  std::string status = "OPEN";
  i64 revision = 1;
};

struct Registry {
  std::unordered_map<std::string, Match> items;
  std::map<std::string, std::set<std::string>> leagues;
  std::map<std::string, i64> status_counts;
  std::size_t size() const;
  bool contains(const std::string &id) const;
  const Match &get(const std::string &id) const;
  void add(const Match &match);
  Match replace(const Match &match);
  Match remove(const std::string &id);
  std::vector<Match> all() const;
  std::vector<Match> snapshot() const;
  void restore(const std::vector<Match> &snapshot);
};

struct RewindResult {
  std::vector<Match> state;
  i64 actual = 0;
};

struct Journal {
  std::deque<std::vector<Match>> snapshots;
  void capture(const std::vector<Match> &snapshot);
  RewindResult rewind(i64 steps);
  std::size_t depth() const;
};

struct Probabilities {
  i64 home = 0;
  i64 draw = 0;
  i64 away = 0;
};

struct EdgeSet {
  i64 home = 0;
  i64 draw = 0;
  i64 away = 0;
};

struct Summary {
  i64 matches = 0;
  i64 open = 0;
  i64 voided = 0;
  i64 settled = 0;
  i64 avg_home = 0;
  i64 median_edge = 0;
  i64 p90_edge = 0;
  i64 outliers = 0;
  std::string top = "-";
};

struct Parsed {
  bool present = false;
  std::string command;
  Tokens tokens;
};

Parsed tokenize_line(const std::string &line);
i64 parse_int(const std::string &value, i64 low, i64 high);
std::string parse_text(const std::string &value);
std::string parse_choice(const std::string &value, const std::vector<std::string> &choices);

Match build_match(const Tokens &tokens);
Match apply_fields(const Match &match, const Tokens &tokens);
Probabilities model_probabilities(const Match &match);
i64 implied_probability(i64 odds);
EdgeSet edges(const Match &match);
std::string recommended(const Match &match);

i64 top_edge(const Match &match);
i64 top_probability(const Match &match);
std::vector<Match> filter_records(const std::vector<Match> &matches,
                                  const std::optional<std::string> &league,
                                  const std::optional<std::string> &status,
                                  const std::string &sort, i64 limit);
std::vector<Match> leaderboard(const std::vector<Match> &matches,
                               const std::optional<std::string> &league, i64 k);

i64 average(const std::vector<i64> &values);
i64 median(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, i64 percent);
i64 outlier_count(const std::vector<i64> &values);
Summary summarize(const std::vector<Match> &matches);
std::string render_report(const Summary &summary);
std::string render_filter_row(const Match &match, i64 probability, i64 edge);

class OperationEngine {
 public:
  std::vector<std::string> register_match(const Tokens &tokens);
  std::vector<std::string> update(const Tokens &tokens);
  std::vector<std::string> remove(const Tokens &tokens);
  std::vector<std::string> evaluate(const Tokens &tokens);
  std::vector<std::string> query(const Tokens &tokens);
  std::vector<std::string> rollback(const Tokens &tokens);

 private:
  Registry repository_;
  Journal journal_;
};
}  // namespace engine
