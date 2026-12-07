#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 MAX_ID = 1000000000;
constexpr i64 MAX_CENTS = 1000000000;
constexpr i64 MAX_STEPS = 1000;
constexpr i64 MAX_FILTER_LIMIT = 500;

std::vector<std::string> lexTokenize(const std::string& line);
bool lexParseInteger(const std::string& text, i64& out);
bool lexValidPeriod(const std::string& text);
bool lexNormalizeCategory(const std::string& text, std::string& out);
bool lexInRange(i64 value, i64 low, i64 high);

struct FilterOptions {
    bool hasCategory = false;
    std::string category;
    bool hasMin = false;
    i64 min = 0;
    bool hasMax = false;
    i64 max = 0;
    std::string sort = "id";
    std::string order = "asc";
    bool hasLimit = false;
    i64 limit = 0;
};

bool lexParseFilterOptions(const std::vector<std::string>& tokens,
                           FilterOptions& options, std::string& bad);

struct Expense {
    i64 ident = 0;
    std::string period;
    std::string category;
    i64 amount = 0;
    i64 day = 0;
    i64 essential = 0;
};

Expense domMakeExpense(i64 ident, const std::string& period, const std::string& category,
                       i64 amount, i64 day, i64 essential);
bool domInvariantsHold(const Expense& expense);
std::string domRowLine(const Expense& expense);
std::string domBudgetStatus(i64 total, bool hasLimit, i64 limit);
bool domUtilizationBps(i64 total, bool hasLimit, i64 limit, i64& out);

class Registry {
public:
    const Expense* find(i64 ident) const;
    bool contains(i64 ident) const;
    void put(const Expense& expense);
    void drop(i64 ident);
    bool budgetFor(const std::string& period, i64& out) const;
    void setBudget(const std::string& period, i64 limit);
    void clearBudget(const std::string& period);
    std::vector<Expense> periodRows(const std::string& period) const;
    std::size_t expenseCount() const;
    std::size_t budgetCount() const;
    i64 revision() const;

private:
    std::unordered_map<i64, Expense> expenses_;
    std::unordered_map<std::string, i64> budgets_;
    i64 revision_ = 0;
};

struct JournalEntry {
    std::string kind;
    i64 ident = 0;
    std::string period;
    bool hadValue = false;
    i64 previous = 0;
    Expense expense{};
};

struct RollbackResult {
    std::vector<std::string> lines;
    i64 actual = 0;
};

class Journal {
public:
    void recordBudget(const std::string& period, bool hadValue, i64 previous);
    void recordAdd(const Expense& expense);
    void recordUpdate(const Expense& oldExpense);
    void recordRemove(const Expense& oldExpense);
    RollbackResult rollback(Registry& registry, i64 steps);
    std::size_t depth() const;

private:
    std::vector<JournalEntry> entries_;
};

class Operations {
public:
    Operations(Registry& registry, Journal& journal);
    std::string setBudget(const std::string& period, i64 limit);
    std::string add(const Expense& expense);
    std::string update(i64 ident, i64 amount, i64 day, const std::string& category,
                       i64 essential);
    std::string remove(i64 ident);

private:
    Registry& registry_;
    Journal& journal_;
};

std::vector<std::string> searchFilter(const Registry& registry, const std::string& period,
                                      const FilterOptions& options);
i64 metMedianValue(const std::vector<i64>& values);
i64 metNearestRank(const std::vector<i64>& values, i64 tenths);
std::vector<std::string> metReport(const Registry& registry, const std::string& period);

struct Routed {
    std::vector<std::string> lines;
    bool stop = false;
};

Routed routeCommand(const std::vector<std::string>& tokens, Operations& operations,
                    Registry& registry, Journal& journal);
int run(std::istream& input, std::ostream& output);

}  // namespace engine
