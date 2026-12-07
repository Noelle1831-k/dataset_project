#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <exception>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>
#include <deque>
#include <sstream>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

constexpr i64 BP_SCALE = 10000;
constexpr i64 MAX_AMOUNT = 10000000;
constexpr i64 MAX_TARGET = 10000000;
constexpr i64 MAX_DUE_DAY = 1000000;
constexpr std::size_t MAX_VALUE_LEN = 24;
constexpr std::size_t MAX_ID_LEN = 24;
constexpr std::size_t MAX_CATEGORY_LEN = 24;
constexpr std::size_t MAX_FIELDS = 8;
constexpr std::size_t MAX_GOALS = 128;
constexpr std::size_t MAX_TXNS = 512;
constexpr std::size_t MAX_CATEGORIES = 48;
constexpr std::size_t JRN_CAPACITY = 96;

enum class Code {
    Ok = 0,
    Syntax,
    Type,
    Range,
    Unknown,
    Duplicate,
    NotFound,
    NoHistory,
    Empty
};

const char *code_token(Code code);

class ProtocolError : public std::exception {
public:
    explicit ProtocolError(Code code) : code_(code) {}
    Code code() const { return code_; }
    const char *what() const noexcept override { return code_token(code_); }

private:
    Code code_;
};

struct ParsedLine {
    std::string verb;
    Fields fields;
};

struct Goal {
    std::string goal_id;
    i64 target_cents = 0;
    i64 funded_cents = 0;
    i64 due_day = 0;
    i64 seq = 0;

    i64 progress_bp() const;
    i64 gap_cents() const;
    std::string status() const;
};

// lexer: strict token decoding
ParsedLine parse_line(const std::string &line);
i64 parse_int(const std::string &text);
i64 need_int(const Fields &fields, const std::string &key);
i64 opt_int(const Fields &fields, const std::string &key, bool &present);
std::string need_str(const Fields &fields, const std::string &key);
bool opt_str(const Fields &fields, const std::string &key, std::string &out);
void reject_extra(const Fields &fields, std::initializer_list<const char *> allowed);

// domain: entity invariants
i64 scale_bp(i64 funded, i64 target);
i64 gap_of(i64 funded, i64 target);
std::string status_for(i64 bp);
void validate_id(const std::string &value);
void validate_category(const std::string &value);
void validate_amount(i64 value, bool allow_zero = false);
void validate_target(i64 value);
void validate_due(i64 value);
void validate_status(const std::string &value);
Goal build_goal(const std::string &goal_id, i64 target_cents, i64 due_day, i64 seq);

// registry: indexed repository
struct Txn {
    std::string kind;
    i64 amount = 0;
    std::string category;
};

struct CategorySlot {
    i64 income = 0;
    i64 expense = 0;
};

struct Registry {
    std::map<std::string, Goal> goals;
    std::vector<std::string> order;
    std::map<std::string, Txn> txns;
    std::map<std::string, CategorySlot> categories;
    i64 income_cents = 0;
    i64 expense_cents = 0;
    i64 next_seq = 1;

    Goal &find_goal(const std::string &goal_id);
    bool has_goal(const std::string &goal_id) const;
    bool has_txn(const std::string &txn_id) const;
    void check_goal_slot() const;
    void check_txn_slot() const;
    void check_category_slot(const std::string &category) const;
    Goal &add_goal(const std::string &goal_id, i64 target_cents, i64 due_day);
    void add_txn(const std::string &txn_id, i64 amount, const std::string &category,
                 const std::string &kind);
    i64 net_cents() const;
    std::size_t goal_count() const;
    std::vector<Goal> goal_list() const;
    std::size_t complete_count() const;
    std::pair<std::string, i64> top_expense_category() const;
    Registry snapshot() const;
    void restore(const Registry &snapshot);
};

struct Summary {
    i64 sum_target = 0;
    i64 sum_funded = 0;
    i64 sum_gap = 0;
    std::vector<i64> values;
};

Summary summarize(const std::vector<Goal> &goals);

// journal: snapshot history
class Journal {
public:
    explicit Journal(std::size_t capacity = JRN_CAPACITY);
    std::size_t depth() const;
    std::size_t capture(const Registry &registry);
    std::size_t rollback(Registry &registry, i64 steps);
    std::string describe() const;

private:
    std::size_t capacity_;
    std::deque<Registry> entries_;
};

// search: filtering and ranking
struct Board {
    std::vector<Goal> rows;
    std::size_t count = 0;
};

Board build_leaderboard(const std::vector<Goal> &goals, const std::string &sort_key,
                        i64 top, bool has_status, const std::string &status,
                        bool has_min_bp, i64 min_bp);
std::vector<std::string> format_leaderboard(const std::string &sort_key, i64 top,
                                            std::size_t count, const Board &board);
bool sort_key_known(const std::string &sort_key);

// metrics: rollups and formatters
i64 mean_floor(const std::vector<i64> &values);
i64 median_floor(const std::vector<i64> &values);
std::string met_income(const std::string &txn_id, i64 amount, i64 total_income, i64 net);
std::string met_expense(const std::string &txn_id, i64 amount, i64 total_expense, i64 net);
std::string met_goal(const Goal &goal);
std::string met_fund(const Goal &goal, i64 amount);
std::string met_alert(const std::string &goal_id, i64 threshold);
std::string met_report(const Goal &goal);
std::string met_summary(const Registry &registry);
std::string met_rollback(i64 steps, i64 restored, std::size_t goal_count, i64 net);
i64 percent_of(i64 bp);

// ops: stateful command engine
class OperationEngine {
public:
    std::vector<std::string> handle(const std::string &verb, const Fields &fields);

private:
    std::vector<std::string> apply_income(const Fields &fields);
    std::vector<std::string> apply_expense(const Fields &fields);
    std::vector<std::string> apply_goal(const Fields &fields);
    std::vector<std::string> apply_fund(const Fields &fields);
    std::vector<std::string> apply_report(const Fields &fields);
    std::vector<std::string> apply_leaderboard(const Fields &fields);
    std::vector<std::string> apply_rollback(const Fields &fields);

    Registry registry_;
    Journal journal_;
};

}  // namespace engine
