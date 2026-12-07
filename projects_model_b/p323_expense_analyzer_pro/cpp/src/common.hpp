#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 AMOUNT_MAX = 100000000LL;
constexpr i64 ID_MIN = 1;
constexpr i64 ID_MAX = 999999;
constexpr i64 DAY_MIN = 1;
constexpr i64 DAY_MAX = 31;
constexpr i64 K_MAX = 64;
constexpr i64 HORIZON_MIN = 1;
constexpr i64 HORIZON_MAX = 365;
constexpr std::size_t MAX_RECORDS = 512;
constexpr std::size_t MAX_CATS = 64;
constexpr std::size_t MAX_JOURNAL = 96;

struct ProtocolError {
    std::string code;
};

struct Expense {
    i64 rid;
    std::string category;
    i64 cents;
    i64 day;
};

struct Snapshot {
    std::unordered_map<i64, Expense> records;
    std::vector<i64> order;
    std::unordered_map<std::string, i64> budgets;
};

struct Registry {
    std::unordered_map<i64, Expense> records;
    std::vector<i64> order;
    std::unordered_map<std::string, i64> budgets;
    i64 total_cents;
};

struct JournalEntry {
    std::string verb;
    Snapshot state;
};

struct Journal {
    std::deque<JournalEntry> entries;
    std::size_t dropped = 0;
};

struct Engine {
    Registry *reg;
    Journal *jrn;
};

struct Scope {
    bool has_category;
    std::string category;
    i64 day_min;
    i64 day_max;
    i64 min_cents;
    i64 max_cents;
    i64 horizon;
};

struct Summary {
    i64 count;
    i64 total;
    i64 avg;
    i64 median;
    i64 p90;
    i64 max;
    i64 min;
    i64 outliers;
    i64 threshold;
};

struct Rollup {
    i64 spend;
    i64 budget;
    i64 remaining;
    i64 util;
};

struct RankRow {
    i64 rank;
    std::string name;
    i64 cents;
    i64 share;
};

struct RankResult {
    std::vector<RankRow> rows;
    i64 total;
    std::size_t categories;
};

std::vector<std::string> tokenize(const std::string &line);
std::string parse_verb(const std::vector<std::string> &tokens);
i64 decode_int(const std::string &text, i64 low, i64 high, const std::string &code);
std::string decode_category(const std::string &text);
void decode_pair(const std::string &token, std::string &key, std::string &value);
void expect_arity(const std::vector<std::string> &tokens, std::size_t count);

Expense make_expense(i64 rid, const std::string &category, i64 cents, i64 day);
i64 utilization(i64 spent, i64 budget);
std::string status_for(i64 spent, i64 budget);
std::string alert_level(i64 util_bps);
Scope default_scope();
bool in_scope(const Expense &rec, const Scope &scope);

bool reg_insert(Registry &reg, const Expense &rec);
bool reg_has(const Registry &reg, i64 rid);
bool reg_replace(Registry &reg, i64 rid, const Expense &rec);
bool reg_remove(Registry &reg, i64 rid);
bool reg_set_budget(Registry &reg, const std::string &category, i64 cents);
i64 reg_budget_of(const Registry &reg, const std::string &category);
std::vector<std::string> reg_categories(const Registry &reg);
std::unordered_map<std::string, i64> reg_spend_by_category(const Registry &reg);
std::vector<Expense> reg_live_records(const Registry &reg);
Snapshot reg_snapshot(const Registry &reg);
void reg_restore(Registry &reg, const Snapshot &snap);
void reg_recalc(Registry &reg);

void jrn_push(Journal &jrn, const std::string &verb, const Snapshot &state);
void jrn_pop(Journal &jrn);
std::size_t jrn_size(const Journal &jrn);
bool jrn_rollback(Journal &jrn, i64 n, Snapshot &out);

void ops_register(Engine &engine, const std::vector<std::string> &tokens, std::vector<std::string> &out);
void ops_update(Engine &engine, const std::vector<std::string> &tokens, std::vector<std::string> &out);
void ops_remove(Engine &engine, const std::vector<std::string> &tokens, std::vector<std::string> &out);
void ops_budget(Engine &engine, const std::vector<std::string> &tokens, std::vector<std::string> &out);
void ops_rollback(Engine &engine, const std::vector<std::string> &tokens, std::vector<std::string> &out);
std::vector<std::string> ops_policy_lines(const std::string &category, i64 spent, i64 budget);

std::vector<Expense> srch_filter(const Registry &reg, const Scope &scope);
RankResult srch_rank(const Registry &reg, i64 k);
i64 srch_scan_days(const std::vector<Expense> &rows);

Summary met_summarize(const std::vector<Expense> &rows);
std::vector<std::string> met_render_report(const Scope &scope, const Summary &summary,
                                           const std::vector<std::string> &blocks,
                                           std::size_t categories, const Rollup &rollup,
                                           i64 basis, i64 projected);
std::vector<std::string> met_render_leaderboard(const RankResult &ranked, i64 k);

Scope parse_scope(const std::vector<std::string> &args);
std::vector<std::string> build_report(const Registry &reg, const Scope &scope);
int run_cli(std::istream &in, std::ostream &out);

}  // namespace engine

#endif
