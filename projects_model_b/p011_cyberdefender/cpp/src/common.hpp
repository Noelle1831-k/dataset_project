#pragma once

#include <algorithm>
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

class ProtocolError {
 public:
  explicit ProtocolError(std::string code) : code_(std::move(code)) {}
  const std::string& code() const { return code_; }

 private:
  std::string code_;
};

struct Threat {
  std::string id;
  int severity = 0;
  int confidence = 0;
  std::string source;
  std::string status = "OPEN";
  i64 revision = 0;
};

struct Validation {
  Status status;
  std::string detail;
};

struct ReportStats {
  i64 total = 0;
  i64 open = 0;
  i64 mitigated = 0;
  i64 ignored = 0;
  i64 critical = 0;
  i64 mean = 0;
  i64 median = 0;
  i64 max_risk = 0;
};

std::vector<std::string> tokenize(const std::string& line);
i64 parseUint(const std::string& token, i64 low, i64 high);
std::string parseId(const std::string& token);
std::string parseSource(const std::string& token);
std::map<std::string, std::string> parsePairs(const std::vector<std::string>& tokens,
                                              const std::vector<std::string>& allowed);
void requireFields(const std::map<std::string, std::string>& pairs,
                   const std::vector<std::string>& names);

Validation validateRanges(int severity, int confidence);
Threat makeThreat(const std::string& id, int severity, int confidence,
                  const std::string& source);
i64 riskOf(const Threat& threat);
Threat cloneThreat(const Threat& threat);
std::string parseStatus(const std::string& token);
bool transitionAllowed(const std::string& oldStatus, const std::string& newStatus);
bool shouldAlert(const Threat& threat);
std::string alertLine(const Threat& threat);

class Registry {
 public:
  bool has(const std::string& id) const;
  const Threat* get(const std::string& id) const;
  void add(const Threat& threat);
  void put(const Threat& threat);
  bool remove(const std::string& id);
  std::vector<Threat> snapshot() const;
  std::size_t count() const;
  int mutations() const;

 private:
  std::map<std::string, Threat> records_;
  int mutation_count_ = 0;
};

struct JournalEntry {
  std::string kind;
  std::string id;
  Threat previous;
};

class JournalLog {
 public:
  void recordRestore(const Threat& previous);
  void recordDelete(const Threat& previous);
  std::size_t depth() const;
  std::pair<int, int> rollback(Registry& registry, int count);

 private:
  std::vector<JournalEntry> entries_;
};

class OperationEngine {
 public:
  Registry registry;
  JournalLog journal;
  std::vector<std::string> handleRegister(const std::vector<std::string>& args);
  std::vector<std::string> handleUpdate(const std::vector<std::string>& args);
  std::vector<std::string> handleRemove(const std::vector<std::string>& args);
  std::vector<std::string> handleRollback(const std::vector<std::string>& args);

 private:
  std::string decodeStatus(const std::string& token) const;
};

bool matches(const Threat& threat, const std::string& status, int min_severity,
             int min_confidence, const std::string& source, bool has_source);
std::vector<Threat> filterRecords(const std::vector<Threat>& records,
                                  const std::string& status, int min_severity,
                                  int min_confidence, const std::string& source,
                                  bool has_source, int limit);
std::vector<Threat> topOpen(const std::vector<Threat>& records, int count);

ReportStats computeReport(const std::vector<Threat>& records);
std::string formatRecord(const Threat& threat);
std::string formatRank(int rank, const Threat& threat);
std::string formatReport(const ReportStats& stats);

std::vector<std::string> dispatch(OperationEngine& engine,
                                  const std::vector<std::string>& tokens);
std::vector<std::string> run(const std::vector<std::string>& lines);

}  // namespace engine
