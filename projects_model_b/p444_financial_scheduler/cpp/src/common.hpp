#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Dup, Range, Syntax, Type, Cmd };

const char *statusCode(Status status);

inline const std::string KIND_INCOME = "income";
inline const std::string KIND_EXPENSE = "expense";
inline const std::string CYCLE_MONTHLY = "monthly";
inline const std::string CYCLE_ONCE = "once";
inline const std::string STATUS_ACTIVE = "active";
inline const std::string STATUS_SUSPENDED = "suspended";
inline const std::vector<std::string> KINDS = {KIND_INCOME, KIND_EXPENSE};
inline const std::vector<std::string> CYCLES = {CYCLE_MONTHLY, CYCLE_ONCE};
inline const std::vector<std::string> STATUSES = {STATUS_ACTIVE, STATUS_SUSPENDED};
inline const std::vector<std::string> FIELDS = {
    "name", "amount", "day", "cycle", "month", "status"};
inline const std::vector<std::string> REQUIRED = {
    "id", "kind", "name", "amount", "day", "cycle"};
inline const std::vector<std::string> OPTIONAL = {"month", "status"};

constexpr i64 AMOUNT_MIN = 1;
constexpr i64 AMOUNT_MAX = 100000000;
constexpr int DAY_MIN = 1;
constexpr int DAY_MAX = 31;
constexpr int MONTH_MAX = 12;
constexpr int MAX_LINE = 512;
constexpr std::size_t MAX_TOKENS = 16;
constexpr std::size_t ID_MAX = 16;
constexpr std::size_t NAME_LEN_MAX = 24;
constexpr int MAX_ENTRIES = 256;
constexpr int MAX_TOP = 50;
constexpr int MAX_LIMIT = 256;
constexpr i64 BUDGET_MAX = 1000000000000LL;
constexpr i64 RATIO_TIGHT = 9000;

struct Entry {
    std::string entryId;
    std::string kind;
    std::string name;
    i64 amount = 0;
    int day = 0;
    std::string cycle;
    int month = 0;
    std::string status;
};

struct Pairs {
    std::map<std::string, std::string> values;

    bool has(const std::string &key) const { return values.count(key) != 0; }
    const std::string &at(const std::string &key) const { return values.at(key); }
};

Status tokenize(const std::string &line, std::vector<std::string> &tokens);
Status splitPair(const std::string &token, std::string &key, std::string &value);
Status collectPairs(const std::vector<std::string> &tokens, Pairs &pairs);
Status decodeInt(const std::string &text, i64 &out);
bool validId(const std::string &text);
bool validName(const std::string &text);
bool missingKeys(const Pairs &pairs, const std::vector<std::string> &required);
bool isComment(const std::string &line);
bool contains(const std::vector<std::string> &items, const std::string &value);

Status checkFields(const Entry &entry);
Status buildEntry(const Entry &candidate, Entry &out);
Status applyPatch(const Entry &entry, const std::string &field,
                  const std::string &raw, Entry &out);
bool inMonthScope(const Entry &entry, int month);
std::string renderEntry(const Entry &entry);

class Registry {
  public:
    int count() const;
    bool containsId(const std::string &id) const;
    const Entry *get(const std::string &id) const;
    std::vector<Entry> entries() const;
    Status add(const Entry &entry);
    Status replace(const Entry &entry);
    bool remove(const std::string &id);
    std::map<std::string, Entry> snapshot() const;
    void restore(const std::map<std::string, Entry> &snapshot);

  private:
    std::map<std::string, Entry> items_;
};

struct JournalRecord {
    std::map<std::string, Entry> snapshot;
    std::string operation;
    std::string entryId;
};

class JournalLog {
  public:
    void record(const std::map<std::string, Entry> &snapshot,
                const std::string &operation, const std::string &entryId);
    int depth() const;
    bool target(i64 steps, std::map<std::string, Entry> &out);
    std::vector<std::string> labels() const;

  private:
    std::deque<JournalRecord> records_;
};

class OperationEngine {
  public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Status registerEntry(const Pairs &pairs, std::string &line);
    Status updateEntry(const Pairs &pairs, std::string &line);
    Status removeEntry(const Pairs &pairs, std::string &line);
    Status rollback(const Pairs &pairs, std::string &line);
    Registry &registry();

  private:
    Status enforceKeys(const Pairs &pairs, const std::vector<std::string> &required,
                       const std::vector<std::string> &optional) const;
    Registry &registry_;
    JournalLog &journal_;
};

struct FilterConfig {
    std::string kind = "any";
    std::string cycle = "any";
    std::string status = "any";
    i64 minAmount = 0;
    i64 maxAmount = 9223372036854775807LL;
    std::string sortKey = "id";
    std::string order = "asc";
    i64 limit = 0;
};

Status parseFilter(const Pairs &pairs, FilterConfig &config);
bool matchesFilter(const Entry &entry, const FilterConfig &config);
Status applyFilter(Registry &registry, const Pairs &pairs,
                   std::vector<std::string> &lines);
Status leaderboard(Registry &registry, const Pairs &pairs,
                   std::vector<std::string> &lines);

struct ReportArgs {
    i64 month = 0;
    i64 horizon = 0;
    i64 budget = 0;
};

struct ReportResult {
    i64 income = 0;
    i64 expense = 0;
    i64 net = 0;
    i64 ratio = 0;
    i64 count = 0;
    i64 shortfall = 0;
    std::string alert;
};

Status parseReport(const Pairs &pairs, ReportArgs &args);
ReportResult project(const Registry &registry, const ReportArgs &args);
std::vector<std::string> renderReport(const ReportResult &result);
std::string handleLine(OperationEngine &engine, const std::string &line, bool &stop);

} // namespace engine

#endif
