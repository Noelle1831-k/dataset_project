#ifndef P236_BUDGET_COMMON_HPP
#define P236_BUDGET_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 MAX_BUDGET = 10000000000LL;
constexpr i64 MAX_EXPENSE = 10000000000LL;
constexpr i64 MAX_INCOME = 100000000000LL;
constexpr i64 SCAN_LIMIT = 1000000000000LL;
constexpr int DAY_MIN = 1;
constexpr int DAY_MAX = 31;
constexpr int ADVICE_LIMIT = 5;
constexpr int MAX_TOP = 100;

struct LexError {
    std::string code;
    explicit LexError(std::string value) : code(std::move(value)) {}
};

struct Category {
    std::string name;
    i64 budget = 0;
    i64 spent = 0;
    i64 count = 0;
    i64 util() const;
    const char *status() const;
    i64 overspend() const;
    i64 remaining() const;
};

struct Snapshot {
    std::string name;
    i64 budget = 0;
    i64 spent = 0;
    i64 count = 0;
};

struct Command {
    std::string verb;
    std::vector<std::string> args;
};

struct JournalEntry {
    std::string kind;
    std::string name;
    bool hasBefore = false;
    Snapshot before;
    i64 income = 0;
    i64 incomeEntries = 0;
};

using Options = std::vector<std::pair<std::string, std::string>>;

struct Registry {
    std::map<std::string, Category> items;
    void add(const Category &category);
    void drop(const std::string &name);
    void restore(const Snapshot &snapshot);
    Category &require(const std::string &name);
    bool contains(const std::string &name) const;
    std::size_t count() const;
    i64 totalBudget() const;
    i64 totalSpent() const;
    i64 totalExpenses() const;
    i64 overCount() const;
    std::vector<i64> budgets() const;
};

struct JournalLog {
    std::deque<JournalEntry> entries;
    std::size_t size() const;
    void record(const std::string &kind, const std::string &name,
                const Snapshot *before, i64 income, i64 incomeEntries);
    std::pair<i64, i64> rollback(std::size_t steps, Registry &repo);
};

struct OperationEngine {
    Registry repo;
    JournalLog journal;
    i64 income = 0;
    i64 incomeEntries = 0;
    std::vector<std::string> dispatch(const std::string &verb,
                                      const std::vector<std::string> &args);
};

Command decodeLine(const std::string &line);
i64 parseIntToken(const std::string &text, i64 low, i64 high);
std::string parseName(const std::string &text);
std::string lowerText(std::string text);
std::string upperText(std::string text);
std::string parseKeyword(const std::string &text,
                         const std::vector<std::string> &allowed);
bool hasKey(const Options &opts, const std::string &key);
std::string optionValue(const Options &opts, const std::string &key);
Options splitOptions(const std::vector<std::string> &tokens,
                     const std::vector<std::string> &allowed);

i64 utilBp(i64 spent, i64 budget);
const char *statusOf(i64 spent, i64 budget);
i64 overspendOf(i64 spent, i64 budget);
i64 remainingOf(i64 spent, i64 budget);
Snapshot snapshotOf(const Category &category);
Category restoreCategory(const Snapshot &snapshot);

i64 metricValue(const Category &category, const std::string &metric);
std::vector<Category *> sortCategories(std::vector<Category *> items,
                                       const std::string &key);
std::vector<Category *> selectCategories(Registry &repo, const Options &opts);
std::vector<std::string> runFilter(Registry &repo,
                                   const std::vector<std::string> &args);
std::vector<std::string> runLeaderboard(Registry &repo,
                                        const std::vector<std::string> &args);

i64 median(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, int pct);
std::string formatRow(const Category &category);
std::string rankLine(int position, const Category &category, i64 value);
std::vector<std::string> buildReport(const OperationEngine &engine);

}  // namespace engine

#endif
