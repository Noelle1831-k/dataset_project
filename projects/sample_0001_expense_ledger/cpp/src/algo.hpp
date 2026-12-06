#ifndef ALGO_HPP
#define ALGO_HPP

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

struct RangeResult {
    ll count;
    ll total;
    ll lo_seen;
    ll hi_seen;
};

struct StatsResult {
    bool valid;
    ll count;
    ll total;
    ll mean;
    ll median;
    ll outliers;
};

bool parse_pos_ll(const std::string& tok, ll& out);
RangeResult compute_range_stats(const std::vector<Expense>& expenses, ll lo, ll hi);
StatsResult compute_summary_stats(const std::vector<Expense>& expenses);
std::vector<std::pair<std::string, ll>> rank_top_categories(const std::map<std::string, ll>& cat_totals, ll k);

#endif
