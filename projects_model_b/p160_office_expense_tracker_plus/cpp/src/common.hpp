#ifndef EXPENSE_COMMON_HPP
#define EXPENSE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 MAX_AMOUNT = 1000000000LL;
constexpr int MAX_STEPS = 1000;
constexpr size_t MAX_TOKEN_LEN = 24;
constexpr i64 UNSET_BUDGET = -1;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CommandError : std::runtime_error {
    std::string code;
    explicit CommandError(const std::string &value)
        : std::runtime_error(value), code(value) {}
};

struct Parsed {
    std::string command;
    std::vector<std::string> args;
};

struct Expense {
    std::string expense_id;
    std::string category;
    i64 amount_cents = 0;
    i64 revision = 0;
};

struct RegistrySnapshot {
    std::map<std::string, Expense> expenses;
    std::map<std::string, i64> budgets;
    i64 revision = 0;
};

Parsed parse_line(const std::string &line);
void expect_arity(const std::vector<std::string> &args, size_t low, size_t high);
std::string decode_id(const std::string &token);
std::string decode_category(const std::string &token);
std::string decode_scope(const std::string &token);
i64 decode_amount(const std::string &token);
int decode_steps(const std::string &token);
int decode_top(const std::string &token);

Status validate_amount(i64 value);
Expense build_expense(const std::string &expense_id, const std::string &category,
                      i64 amount_cents, i64 revision);
bool is_over_budget(i64 spend_cents, i64 limit_cents);
std::string budget_label(i64 limit_cents);

class Registry {
public:
    bool contains(const std::string &expense_id) const;
    void add(const Expense &expense);
    const Expense &require(const std::string &expense_id) const;
    void remove(const std::string &expense_id);
    void set_budget(const std::string &category, i64 limit_cents);
    i64 budget_for(const std::string &category) const;
    i64 spend_for(const std::string &scope) const;
    size_t active_count() const;
    std::vector<Expense> active_items() const;
    std::vector<std::string> category_names() const;
    RegistrySnapshot snapshot() const;
    void restore(const RegistrySnapshot &state);
    i64 revision() const;
    void bump_revision();

private:
    std::map<std::string, Expense> expenses_;
    std::map<std::string, i64> budgets_;
    i64 revision_ = 0;
};

class JournalLog {
public:
    void record(const Registry &registry);
    int rollback(Registry &registry, int steps);
    size_t depth() const;

private:
    std::deque<RegistrySnapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::string register_expense(const std::string &expense_id, const std::string &category, i64 amount);
    std::string update_expense(const std::string &expense_id, i64 amount,
                               const std::string &category, bool change_category);
    std::string remove_expense(const std::string &expense_id);
    std::string set_budget(const std::string &category, i64 limit);
    std::string rollback(int steps);

private:
    void commit();

    Registry &registry_;
    JournalLog &journal_;
};

struct SearchResult {
    Status status = Status::Empty;
    std::vector<Expense> items;
};

struct CategoryRow {
    std::string name;
    i64 spend_cents = 0;
    i64 budget_cents = UNSET_BUDGET;
    int over_budget = 0;
    size_t count = 0;
};

SearchResult filter_items(const std::vector<Expense> &items, const std::string &scope,
                          i64 minimum, i64 maximum);
std::vector<CategoryRow> category_totals(const std::vector<Expense> &items);
std::vector<CategoryRow> category_rows(const Registry &registry);
std::vector<CategoryRow> ranked_categories(const std::vector<Expense> &items, int limit);

struct Stats {
    size_t count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
};

Stats expense_stats(const std::vector<Expense> &items);
std::vector<std::string> render_filter(const SearchResult &result);
std::string render_stats(const std::string &scope, const std::vector<Expense> &items, i64 limit);
std::vector<std::string> render_top(const std::vector<CategoryRow> &rows);
std::vector<std::string> render_categories(const Registry &registry);

}  // namespace engine

#endif
