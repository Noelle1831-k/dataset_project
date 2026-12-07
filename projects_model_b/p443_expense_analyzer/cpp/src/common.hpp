#ifndef EXPENSE_COMMON_HPP
#define EXPENSE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Expense {
    std::string ident;
    std::string category;
    i64 amount;
};

struct Budget {
    std::string category;
    i64 limit;
};

struct CategoryRow {
    std::string category;
    i64 spend;
    i64 limit;
    i64 remaining;
    std::string status;
};

class ProtocolError : public std::runtime_error {
public:
    explicit ProtocolError(const std::string &code)
        : std::runtime_error(code), code(code) {}
    std::string code;
};

std::vector<std::string> tokenize(const std::string &line);
std::string command_of(const std::vector<std::string> &tokens);
std::string decode_id(const std::string &token);
std::string decode_category(const std::string &token);
i64 decode_int(const std::string &token, i64 low, i64 high, const std::string &code);
i64 decode_amount(const std::string &token);
i64 decode_steps(const std::string &token);
i64 decode_k(const std::string &token);

Expense build_expense(const std::string &ident, const std::string &category, i64 amount);
Budget build_budget(const std::string &category, i64 limit);
std::string classify(i64 spend, i64 limit);
CategoryRow project_row(const std::string &category, i64 spend, i64 limit);
i64 overrun(i64 spend, i64 limit);

class Repository {
public:
    bool has_expense(const std::string &ident) const;
    void add_expense(const Expense &expense);
    void replace_expense(const Expense &expense);
    void delete_expense(const std::string &ident);
    const Expense *get_expense(const std::string &ident) const;
    void set_budget(const std::string &category, i64 limit);
    void clear_budget(const std::string &category);
    i64 budget_limit(const std::string &category) const;
    int count() const;
    i64 total_spend() const;
    i64 spend_for(const std::string &category) const;
    std::vector<Expense> ordered_expenses() const;
    std::vector<std::string> category_names() const;
    std::unordered_map<std::string, i64> spend_map() const;
    i64 budget_total() const;

private:
    std::unordered_map<std::string, Expense> expenses_;
    std::map<std::string, i64> budgets_;
};

struct JournalEntry {
    std::string kind;
    std::string key;
    bool had_prev;
    std::string category;
    i64 amount;
    i64 limit;

    JournalEntry(const std::string &kind_value, const std::string &key_value)
        : kind(kind_value), key(key_value), had_prev(false), amount(0), limit(0) {}
};

class JournalLog {
public:
    void record_register(const std::string &ident);
    void record_update(const Expense &previous);
    void record_remove(const Expense &previous);
    void record_budget(const std::string &category, i64 old_limit);
    int rewind(Repository &repository, int steps);
    int depth() const;

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine();
    std::vector<std::string> register_expense(const std::string &ident,
                                              const std::string &category,
                                              i64 amount);
    std::vector<std::string> update_expense(const std::string &ident,
                                            const std::string &category,
                                            i64 amount);
    std::vector<std::string> remove_expense(const std::string &ident);
    std::vector<std::string> set_budget(const std::string &category, i64 limit);
    std::vector<std::string> rollback(int steps);
    std::vector<std::string> report(const std::string &category = "");
    std::vector<std::string> leaderboard(int width, const std::string &category = "");

private:
    std::vector<std::string> alert_lines(const std::string &category) const;
    Repository repository_;
    JournalLog journal_;
};

std::vector<CategoryRow> build_rows(const Repository &repository,
                                    const std::string &category = "");
std::vector<Expense> collect_leaderboard(const Repository &repository, int width,
                                         const std::string &category = "");
std::vector<i64> derive_amounts(const Repository &repository,
                                const std::string &category = "");

std::vector<std::string> format_report(const std::vector<CategoryRow> &rows);
std::string summary_line(const std::vector<CategoryRow> &rows);
std::string stats_line(const std::vector<i64> &values);
std::vector<std::string> format_leaderboard(const std::vector<Expense> &selected,
                                            i64 overall_total);

int run(std::istream &input, std::ostream &output);

}  // namespace engine

#endif
