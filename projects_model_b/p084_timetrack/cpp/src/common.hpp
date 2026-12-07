#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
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

enum class Status {
    Ok,
    Syntax,
    BadArg,
    Range,
    Exists,
    NotFound,
    Limit,
    Unknown,
    Empty
};

inline constexpr i64 MIN_MINUTES = 1;
inline constexpr i64 MAX_MINUTES = 1440;
inline constexpr std::size_t MAX_ACTIVE = 2000;
inline constexpr i64 MAX_PERIOD = 1000000;
inline constexpr i64 MAX_LIMIT = 10000;
inline constexpr i64 MAX_ROLLBACK = 1000;
inline constexpr std::size_t IDENT_MAX = 12;
inline constexpr std::size_t CATEGORY_MIN = 2;
inline constexpr std::size_t CATEGORY_MAX = 8;

class LexError {
public:
    explicit LexError(Status status) : status_(status) {}
    Status status() const { return status_; }

private:
    Status status_;
};

struct Activity {
    std::string ident;
    std::string category;
    i64 minutes;
};

std::string statusLine(Status status);
Activity makeActivity(const std::string &ident, const std::string &category, i64 minutes);
int compareText(const std::string &left, const std::string &right);
int directionFor(const std::string &order);
std::string canonicalRow(const Activity &activity);

std::vector<std::string> splitTokens(const std::string &line);
i64 decodeInt(const std::string &text, i64 low, i64 high);
std::string decodeIdent(const std::string &text);
std::string decodeCategory(const std::string &text);
std::unordered_map<std::string, std::string> parseOptions(
    const std::vector<std::string> &tokens, const std::set<std::string> &allowed);
void requireArity(const std::vector<std::string> &tokens, std::size_t expected);

class Registry {
public:
    using Snapshot = std::vector<Activity>;

    const Activity *find(const std::string &ident) const;
    void insert(const Activity &activity);
    Activity replaceMinutes(const std::string &ident, i64 minutes);
    Activity remove(const std::string &ident);
    std::vector<Activity> entries() const;
    std::size_t activeCount() const;
    i64 totalMinutes() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);

private:
    std::unordered_map<std::string, Activity> items_;
};

class Journal {
public:
    void record(Registry::Snapshot snapshot);
    std::size_t depth() const;
    std::size_t rollback(std::size_t steps, Registry &registry);
    void clear();

private:
    std::vector<Registry::Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> add(const std::string &ident, const std::string &category, i64 minutes);
    std::vector<std::string> update(const std::string &ident, i64 minutes);
    std::vector<std::string> remove(const std::string &ident);
    std::vector<std::string> rollback(std::size_t steps);

private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<Activity> selectActivities(
    const std::vector<Activity> &entries, const std::string *category, i64 low, i64 high);
std::vector<Activity> sortActivities(
    const std::vector<Activity> &entries, const std::string &field, const std::string &order);

struct CategoryRow {
    std::string category;
    i64 total;
    i64 count;
};

struct QueryResult {
    std::size_t matched;
    std::vector<Activity> rows;
};

struct Leaderboard {
    std::vector<CategoryRow> groups;
    std::vector<CategoryRow> selected;
};

std::vector<CategoryRow> aggregateCategories(const std::vector<Activity> &entries);
Leaderboard rankCategories(const std::vector<Activity> &entries, std::size_t limit);
QueryResult runQuery(const std::vector<Activity> &entries, const std::string *category,
                     i64 low, i64 high, const std::string &field,
                     const std::string &order, std::size_t limit);

struct Report {
    i64 count;
    i64 total;
    i64 mean;
    i64 median;
    i64 p90;
    i64 maximum;
    i64 minimum;
};

Report computeReport(const std::vector<Activity> &entries);
std::string renderReport(const Report &report);
std::vector<std::string> renderQuery(std::size_t matched, const std::vector<Activity> &rows);
std::vector<std::string> renderBoard(const Leaderboard &board);

}  // namespace engine
