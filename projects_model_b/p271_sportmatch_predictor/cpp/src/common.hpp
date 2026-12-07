#ifndef SPORTMATCH_COMMON_HPP
#define SPORTMATCH_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 BASIS = 10000;
constexpr i64 DRAW_WEIGHT = 1200;
constexpr i64 FORM_MAX = 1000;
constexpr i64 ADVANTAGE_MAX = 500;
constexpr std::size_t MAX_SNAPSHOTS = 200;

enum class Status { Pending, Predicted, Resolved };

/** A fixture with statistical inputs, prediction output and result record. */
struct Match {
  std::string mid;
  std::string sport;
  std::string home;
  std::string away;
  i64 formHome = 0;
  i64 formAway = 0;
  i64 advantage = 0;
  i64 h2h = 0;
  Status status = Status::Pending;
  i64 pHome = 0;
  i64 pDraw = 0;
  i64 pAway = 0;
  std::string pick;
  i64 confidence = 0;
  i64 goalsHome = 0;
  i64 goalsAway = 0;
  std::string outcome;
  i64 score = 0;
  i64 hit = 0;
};

/** One tokenized input line; verb is empty for blank input. */
struct Tokens {
  std::string verb;
  std::vector<std::string> args;
};

/** Command result: success flag plus buffered output lines. */
struct Outcome {
  bool ok = false;
  std::vector<std::string> lines;
};

struct Probability {
  i64 home = 0;
  i64 draw = 0;
  i64 away = 0;
  std::string pick;
  i64 confidence = 0;
};

struct Counts {
  i64 pending = 0;
  i64 predicted = 0;
  i64 resolved = 0;
};

/** Indexed, insertion-ordered entity repository. */
struct Registry {
  std::vector<Match> items;
  std::unordered_map<std::string, std::size_t> index;

  bool addMatch(const Match &match);
  Match *find(const std::string &mid);
  const Match *find(const std::string &mid) const;
  std::size_t size() const;
  const std::vector<Match> &all() const;
  Counts counts() const;
  std::vector<std::string> sports() const;
  Registry snapshot() const;
  std::size_t restore(const Registry &frozen);
};

/** Baseline snapshot at index 0, one additional snapshot per mutation. */
struct Journal {
  std::vector<Registry> snapshots;

  explicit Journal(const Registry &base);
  std::size_t depth() const;
  void record(const Registry &registry);
  bool rollback(Registry &registry, i64 steps, i64 &restored);
};

// lexer.cpp
Tokens tokenizeLine(const std::string &line);
bool parseInteger(const std::string &token, i64 &value);
bool boundedInteger(const std::string &token, i64 low, i64 high, i64 &value, std::string &code);
bool validId(const std::string &token);
bool validTeam(const std::string &token);
bool decodeSport(const std::string &token, std::string &sport);
bool arityOk(const std::vector<std::string> &args, std::size_t expected);

// domain.cpp
std::string statusName(Status status);
Match buildMatch(const std::string &mid, const std::string &sport,
                 const std::string &home, const std::string &away);
Probability computeProbabilities(const Match &match);
void applyPrediction(Match &match);
std::string outcomeOf(i64 goalsHome, i64 goalsAway);
i64 scoreAgainst(const Match &match, const std::string &outcome, i64 &hit);
bool isConsistent(const Match &match);

// ops.cpp
Outcome opRegister(Registry &registry, const std::vector<std::string> &args);
Outcome opFeature(Registry &registry, const std::vector<std::string> &args);
Outcome opPredict(Registry &registry, const std::vector<std::string> &args);
Outcome opResult(Registry &registry, const std::vector<std::string> &args);

// search.cpp
std::vector<const Match *> scoredMatches(const Registry &registry);
std::vector<const Match *> filterMatches(const Registry &registry, const std::string &sport, i64 minimum);
std::vector<const Match *> leaderboard(const Registry &registry, i64 limit);
const Match *bestResolved(const Registry &registry);

// metrics.cpp
i64 meanOf(const std::vector<i64> &values);
i64 medianOf(std::vector<i64> values);
i64 percentile90(std::vector<i64> values);
std::string formatPrediction(const Match &match);
std::string formatResult(const Match &match);
std::vector<std::string> formatReport(const Match &match);
std::vector<std::string> evaluateMetrics(const Registry &registry);

}  // namespace engine

#endif  // SPORTMATCH_COMMON_HPP
