#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdbool>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <climits>
#include <cinttypes>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <deque>
#include <algorithm>
#include <functional>
#include <utility>

namespace engine {

using i64 = long long;

constexpr i64 SEV_MIN = 1;
constexpr i64 SEV_MAX = 10;
constexpr i64 DUR_MAX = 1440;
constexpr i64 HIGH_SEV = 8;
constexpr i64 MAX_ENTRIES = 4096;
constexpr i64 MAX_HISTORY = 1000;
constexpr i64 MAX_RANK = 50;
constexpr i64 DEFAULT_RANK = 5;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
  std::string code;
  explicit ProtocolError(const std::string& value) : code(value) {}
};

using Fields = std::map<std::string, std::string>;

struct Parsed {
  std::string command;
  Fields fields;
};

struct Entry {
  std::string sid;
  std::string patient;
  std::string symptom;
  i64 severity = 0;
  i64 duration = 0;
  i64 rev = 1;
};

struct Registry {
  std::unordered_map<std::string, Entry> entries;
  std::unordered_map<std::string, i64> order;
  std::map<std::string, i64> counters;
  i64 nextSeq = 1;

  bool has(const std::string& sid) const;
  Entry* find(const std::string& sid);
  const Entry* find(const std::string& sid) const;
  i64 seqOf(const std::string& sid) const;
  std::size_t size() const;
  bool full() const;
  bool add(const Entry& entry, i64 seq = -1);
  bool replace(const Entry& entry, i64 seq = -1);
  bool remove(const std::string& sid);
  std::vector<Entry> allEntries() const;
  std::vector<std::string> renderIndex() const;
};

struct JournalFrame {
  std::string kind;
  std::string sid;
  Entry prior;
  bool hasPrior = false;
  i64 seq = 0;
};

struct Journal {
  std::vector<JournalFrame> frames;
  std::size_t limit = static_cast<std::size_t>(MAX_HISTORY);
  i64 replayed = 0;

  void record(const std::string& kind, const std::string& sid,
              const Entry* prior, i64 priorSeq);
  std::size_t size() const;
  std::string peek() const;
  i64 rollback(Registry& registry, i64 count);
  std::string summary() const;
};

std::string toLower(const std::string& text);
std::vector<std::string> tokenize(const std::string& line);
Fields splitFields(const std::vector<std::string>& tokens);
std::string decodeName(const std::string& text);
std::string decodeId(const std::string& text);
i64 decodeInt(const std::string& text, i64 low, i64 high);
void requireKeys(const Fields& fields, const std::vector<std::string>& required,
                 const std::vector<std::string>& optional);
Parsed parseLine(const std::string& line);

Entry makeEntry(const std::string& sid, const std::string& patient,
                const std::string& symptom, i64 severity, i64 duration);
Entry restoreEntry(const Entry& data);
std::string renderEntry(const Entry& entry);
bool isHighSeverity(i64 severity);
std::string statusName(Status status);

std::vector<std::string> handleLog(Registry& registry, Journal& journal,
                                   const Fields& fields);
std::vector<std::string> handleUpdate(Registry& registry, Journal& journal,
                                      const Fields& fields);
std::vector<std::string> handleRemove(Registry& registry, Journal& journal,
                                      const Fields& fields);
std::vector<std::string> handleRollback(Registry& registry, Journal& journal,
                                        const Fields& fields);

struct Criteria {
  bool hasPatient = false;
  bool hasSymptom = false;
  std::string patient;
  std::string symptom;
  i64 minSev = SEV_MIN;
  i64 maxSev = SEV_MAX;
};

Criteria parseFilter(const Fields& fields);
bool matchEntry(const Entry& entry, const Criteria& criteria);
std::vector<Entry> filterEntries(const Registry& registry, const Criteria& criteria);
std::vector<std::string> renderFilter(const std::vector<Entry>& entries);

struct RankRow {
  std::string patient;
  i64 avgBp = 0;
  i64 count = 0;
};

struct RankOptions {
  bool hasSymptom = false;
  std::string symptom;
  i64 rank = DEFAULT_RANK;
};

RankOptions parseLeaderboard(const Fields& fields);
std::vector<RankRow> leaderboard(const Registry& registry, const RankOptions& options);
std::vector<std::string> renderLeaderboard(const std::vector<RankRow>& rows);

i64 percentile90(const std::vector<i64>& values);
i64 medianValue(const std::vector<i64>& values);

struct Rollup {
  bool valid = false;
  i64 count = 0;
  i64 avgBp = 0;
  i64 maxSev = 0;
  i64 totalDur = 0;
  i64 medDur = 0;
  i64 p90Dur = 0;
};

Rollup computeRollup(const std::vector<Entry>& entries);

struct ReportScope {
  std::string key;
  std::string value;
};

ReportScope parseReport(const Fields& fields);
std::string renderReport(const ReportScope& scope, const Rollup& stats);
std::string severityBand(i64 avgBp);
i64 clampSeverity(i64 value);

}  // namespace engine
