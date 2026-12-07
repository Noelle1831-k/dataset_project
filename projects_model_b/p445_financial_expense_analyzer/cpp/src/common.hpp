#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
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

constexpr i64 kAmountMax = 1000000000LL;
constexpr i64 kDayMin = 1;
constexpr i64 kDayMax = 366;
constexpr i64 kLimitMax = 1000000000LL;
constexpr i64 kBps = 10000;
constexpr i64 kWatchBps = 9000;
constexpr i64 kTopMax = 1000000LL;

struct Token {
    std::string text;
    int index;
};

struct IntResult {
    bool ok;
    i64 value;
    std::string error;
};

struct Expense {
    std::string ident;
    std::string category;
    i64 amount;
    int day;
};

struct Snapshot {
    std::string action;
    std::string ident;
    std::string category;
    i64 amount = 0;
    int day = 0;
    bool had_budget = false;
    i64 limit_cents = 0;
};

struct BudgetAlert {
    std::string category;
    i64 spent = 0;
    bool budgeted = false;
    i64 limit_cents = 0;
    std::string status;
    i64 used_bps = 0;
    i64 over = 0;
};

struct CategoryRank {
    std::string name;
    i64 spent;
};

struct CommandResult {
    std::vector<std::string> lines;
    bool stop = false;
};

std::vector<Token> lex_tokenize(const std::string &line);
IntResult lex_int(const Token &token, i64 low, i64 high, const std::string &range_error);
IntResult lex_positive(const Token &token, i64 high, const std::string &range_error);
IntResult lex_ident(const Token &token);
IntResult lex_category(const Token &token);
bool lex_valid_ident(const std::string &text);
bool lex_valid_category(const std::string &text);

void dom_classify(i64 spent, bool budgeted, i64 limit_cents, std::string &status, i64 &used_bps);
bool dom_expense_invariants(const Expense &expense);

struct Registry {
    std::unordered_map<std::string, Expense> expenses;
    std::map<std::string, i64> budgets;

    void add(const Expense &expense);
    Expense *find(const std::string &ident);
    const Expense *find(const std::string &ident) const;
    bool remove(const std::string &ident, Expense &removed);
    void restore(const Expense &expense);
    Expense *update(const std::string &ident, i64 amount, int day);
    void set_budget(const std::string &category, i64 limit_cents);
    void drop_budget(const std::string &category);
    bool budget(const std::string &category, i64 &limit_cents) const;
    std::vector<std::string> names() const;
    i64 category_total(const std::string &category) const;
    int category_count(const std::string &category) const;
    std::size_t size() const;
};

class JournalLog {
public:
    void record(const Snapshot &snapshot);
    std::size_t size() const;
    i64 rollback(i64 steps, Registry &registry);

private:
    std::vector<Snapshot> entries_;
    void apply_one(const Snapshot &snapshot, Registry &registry);
};

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;

    std::string register_expense(const std::string &ident, const std::string &category,
                                 i64 amount, int day, std::vector<std::string> &lines);
    std::string update_expense(const std::string &ident, i64 amount, int day,
                               std::vector<std::string> &lines);
    std::string remove_expense(const std::string &ident, std::vector<std::string> &lines);
    std::string set_budget(const std::string &category, i64 limit_cents,
                           std::vector<std::string> &lines);
    std::string rollback(i64 steps, std::vector<std::string> &lines);
};

BudgetAlert ops_alert(const Registry &registry, const std::string &category);

std::vector<Expense> search_category(const Registry &registry, const std::string &category);
std::vector<Expense> search_ranked(const Registry &registry, i64 limit);
std::vector<CategoryRank> search_category_ranks(const Registry &registry, std::size_t display = 3);
i64 search_total(const std::vector<Expense> &expenses);

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry &registry) : registry_(registry) {}
    std::vector<std::string> summary() const;
    std::vector<std::string> category(const std::string &name) const;

private:
    const Registry &registry_;
};

std::vector<std::string> met_render_top(const Registry &registry, i64 limit);
CommandResult route_line(OperationEngine &engine, const std::string &line);
void run_engine(std::istream &input, std::ostream &output);

}  // namespace engine
