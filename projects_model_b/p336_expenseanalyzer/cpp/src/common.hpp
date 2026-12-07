#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr std::size_t ID_MAX = 16;
constexpr std::size_t CATEGORY_MAX = 24;
constexpr i64 AMOUNT_MAX = 100000000LL;
constexpr i64 BUDGET_MAX = 1000000000LL;
constexpr int ESSENTIAL = 1;
constexpr int OPTIONAL = 0;

struct ProtocolError {
    std::string code;
    explicit ProtocolError(std::string value) : code(std::move(value)) {}
};

struct Expense {
    std::string recordId;
    std::string category;
    i64 amount;
    int essential;
};

struct Registry {
    std::unordered_map<std::string, Expense> items;
    int size() const;
    bool contains(const std::string &recordId) const;
    bool insert(const Expense &expense);
    void put(const Expense &expense);
    const Expense *get(const std::string &recordId) const;
    bool remove(const std::string &recordId);
    std::vector<Expense> records() const;
    std::unordered_map<std::string, Expense> snapshot() const;
    void restore(const std::unordered_map<std::string, Expense> &saved);
    std::unordered_map<std::string, std::pair<i64, int>> categoryTotals() const;
};

struct Snapshot {
    std::unordered_map<std::string, Expense> entries;
    i64 budget = 0;
};

struct Journal {
    std::vector<Snapshot> snapshots;
    int depth() const;
    void remember(const std::unordered_map<std::string, Expense> &entries, i64 budget);
    bool rollback(int steps, Snapshot &saved);
    void clear();
};

struct Summary {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 essential = 0;
    i64 optional = 0;
    i64 over = 0;
    i64 budget = 0;
    std::string status;
};

struct CategoryRow {
    std::string category;
    i64 total;
    i64 records;
};

struct OperationEngine {
    Registry registry;
    Journal journal;
    i64 budget = 0;
    std::vector<std::string> execute(const std::string &command,
                                     const std::vector<std::string> &args);
    void remember();
    std::vector<std::string> applyRegister(const std::vector<std::string> &args);
    std::vector<std::string> applyUpdate(const std::vector<std::string> &args);
    std::vector<std::string> applyRemove(const std::vector<std::string> &args);
    std::vector<std::string> applyInspect(const std::vector<std::string> &args);
    std::vector<std::string> applyFilter(const std::vector<std::string> &args);
    std::vector<std::string> applyLeaderboard(const std::vector<std::string> &args);
    std::vector<std::string> applyReport(const std::vector<std::string> &args);
    std::vector<std::string> applyBudget(const std::vector<std::string> &args);
    std::vector<std::string> applyRollback(const std::vector<std::string> &args);
};

std::string parseName(const std::string &text, std::size_t maximum, const std::string &label);
i64 parseInteger(const std::string &text, i64 low, i64 high, const std::string &label);
void requireArity(const std::vector<std::string> &args, std::size_t expected);
bool decodeLine(const std::string &raw, std::string &command, std::vector<std::string> &args);

Expense makeExpense(const std::string &recordId, const std::string &category, i64 amount, int essential);
bool isValidEssential(int flag);
std::string budgetStatus(i64 total, i64 budget);

std::vector<Expense> filterRecords(const std::vector<Expense> &records,
                                   const std::string &category, i64 low, i64 high);
std::vector<CategoryRow> rankCategories(
    const std::unordered_map<std::string, std::pair<i64, int>> &cells, int limit);
std::vector<i64> collectAmounts(const std::vector<Expense> &records);

std::vector<std::string> renderRecord(const Expense &item);
Summary calculate(const std::vector<Expense> &records, i64 budget);
std::vector<std::string> renderReport(const Summary &summary);
std::vector<std::string> renderFilter(const std::vector<Expense> &rows);
std::vector<std::string> renderLeaderboard(const std::vector<CategoryRow> &rows);

}  // namespace engine
