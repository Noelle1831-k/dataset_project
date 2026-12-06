#ifndef APP_HPP
#define APP_HPP

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

using ll = long long;

struct Expense {
    ll id;
    std::string category;
    ll cents;
    std::string label;
    bool active;
};

struct UndoAction {
    bool is_add;
    ll expense_id;
};

struct LedgerStore {
    ll next_id;
    std::vector<Expense> expenses;
    std::map<std::string, ll> budgets;
    std::map<std::string, ll> cat_totals;
    std::vector<UndoAction> undo_stack;
    ll total_cents;
    ll active_count;
};

// parser.cpp
std::vector<std::string> tokenize_line(const std::string& raw_line);
bool parse_pos_ll(const std::string& tok, ll& out);
bool parse_range_bounds(const std::string& tok_lo, const std::string& tok_hi, ll& lo, ll& hi);

// store.cpp
void store_init(LedgerStore& store);
Expense *store_get_expense(LedgerStore& store, ll eid);
void store_apply_delta(LedgerStore& store, const std::string& cat, ll delta, ll count_delta);

// history.cpp
void history_record(LedgerStore& store, bool is_add, ll eid);
void history_revert_last(LedgerStore& store, std::vector<std::string>& out);

// mutations.cpp
void cmd_set_budget(LedgerStore& store, const std::string& cat, ll cents, std::vector<std::string>& out);
void cmd_add_expense(LedgerStore& store, const std::string& cat, ll cents, const std::string& label, std::vector<std::string>& out);
void cmd_delete_expense(LedgerStore& store, ll eid, std::vector<std::string>& out);

// query.cpp
void cmd_list_category(const LedgerStore& store, const std::string& cat, std::vector<std::string>& out);
void cmd_query_range(const LedgerStore& store, ll lo, ll hi, std::vector<std::string>& out);

// ranking.cpp
std::vector<std::string> sorted_category_names(const LedgerStore& store);
void cmd_top_categories(const LedgerStore& store, ll k, std::vector<std::string>& out);

// analytics.cpp
void cmd_summary(const LedgerStore& store, std::vector<std::string>& out);
void cmd_stats(const LedgerStore& store, std::vector<std::string>& out);

#endif
