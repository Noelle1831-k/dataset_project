#ifndef BUDGET_COMMON_HPP
#define BUDGET_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr std::size_t MAX_ID_LEN = 16;
constexpr i64 MIN_AMOUNT = 1;
constexpr i64 MAX_AMOUNT = 100000000;
constexpr i64 MIN_LIMIT = 1;
constexpr i64 MAX_LIMIT = 100000000;
constexpr i64 MAX_BPS = 100000;
constexpr i64 NEAR_BPS = 9000;
constexpr i64 FULL_BPS = 10000;
constexpr std::size_t TOP_SIZE = 3;

struct Envelope {
  std::string ident;
  i64 limit = 0;
  i64 spent = 0;
};

struct Snapshot {
  std::vector<Envelope> entries;
  i64 alerts = 0;
};

struct LexResult {
  Status code = Status::Empty;
  i64 value = 0;
};

struct OpResult {
  std::vector<std::string> lines;
  bool stop = false;
};

// lexer.cpp
std::vector<std::string> splitTokens(const std::string &line);
bool isIdentifier(const std::string &token);
LexResult decodeInt(const std::string &token, i64 low, i64 high);
bool isKnown(const std::string &head);
bool arityOk(const std::string &head, std::size_t nargs);
std::string usageOf(const std::string &head);

// domain.cpp
i64 utilBps(const Envelope &env);
std::string statusOf(const Envelope &env);
i64 remainingOf(const Envelope &env);
bool matchesMode(const Envelope &env, const std::string &mode);
bool isMode(const std::string &token);
Snapshot snapshotOf(const std::vector<Envelope> &envelopes, i64 alerts);
std::vector<Envelope> restoreSnapshot(const Snapshot &snap, i64 &alertsOut);

// registry.cpp
class Registry {
 public:
  bool has(const std::string &ident) const;
  Envelope *get(const std::string &ident);
  const Envelope *find(const std::string &ident) const;
  void add(const Envelope &env);
  bool drop(const std::string &ident);
  std::size_t count() const;
  std::vector<Envelope> items() const;
  void load(const std::vector<Envelope> &envelopes);
  i64 totalLimit() const;
  i64 totalSpent() const;
  std::size_t countStatus(const std::string &status) const;
  std::vector<i64> spentValues() const;

 private:
  std::unordered_map<std::string, Envelope> by_id_;
  std::vector<std::string> order_;
};

// journal.cpp
class JournalLog {
 public:
  explicit JournalLog(std::size_t capacity = 256);
  void record(const std::vector<Envelope> &envelopes, i64 alerts);
  std::size_t depth() const;
  void reset();
  bool rollback(i64 steps, std::vector<Envelope> &out, i64 &alertsOut);

 private:
  std::deque<Snapshot> frames_;
  std::size_t capacity_;
};

// ops.cpp
class OperationEngine {
 public:
  OperationEngine(Registry &registry, JournalLog &journal);
  std::vector<std::string> registerEnvelope(const std::string &ident,
                                            const std::string &limitToken);
  std::vector<std::string> spend(const std::string &ident, const std::string &amountToken);
  std::vector<std::string> adjust(const std::string &ident, const std::string &deltaToken);
  std::vector<std::string> removeEnvelope(const std::string &ident);
  i64 alerts() const;
  void setAlerts(i64 value);
  Registry &registry();
  JournalLog &journal();

 private:
  Registry &registry_;
  JournalLog &journal_;
  i64 alerts_ = 0;
};

// search.cpp
std::vector<Envelope> filterEnvelopes(const std::vector<Envelope> &envelopes,
                                      const std::string &mode, i64 minBps, i64 maxBps);
std::vector<Envelope> topK(const std::vector<Envelope> &envelopes, std::size_t k);
std::size_t countOver(const std::vector<Envelope> &envelopes);

// metrics.cpp
std::string errSyntax(const std::string &usage);
std::string errBadArg(const std::string &field);
std::string errDupId(const std::string &ident);
std::string errNoId(const std::string &ident);
std::string errUnknown(const std::string &head);
i64 floorBps(i64 spent, i64 limit);
i64 medianOf(std::vector<i64> values);
i64 percentile90(std::vector<i64> values);
std::vector<std::string> buildReport(const Registry &registry, i64 alerts);

}  // namespace engine

#endif
