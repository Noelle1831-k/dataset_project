#ifndef RETAIL_COMMON_HPP
#define RETAIL_COMMON_HPP
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
const int MAX_STORES = 64;
const int MAX_SKUS = 32;
const i64 MAX_STOCK = 100000;

struct Sku {
    std::string name;
    i64 qty = 0;
    i64 avg_cost = 0;
    i64 price = 0;
};

struct Store {
    std::string sid;
    std::string region;
    i64 initial_cash = 0;
    i64 cash = 0;
    i64 revenue = 0;
    i64 units = 0;
    i64 days = 0;
    i64 lift_bps = 0;
    i64 lift_days = 0;
    std::unordered_map<std::string, Sku> items;
};

struct Parsed {
    bool ok = false;
    std::string code;
    std::string cmd;
    std::vector<std::string> args;
};

struct Result {
    bool ok = false;
    std::string code;
    std::string line;
};

struct JournalEntry {
    std::string cmd;
    std::vector<std::string> args;
};

struct Totals {
    i64 count = 0;
    i64 net = 0;
    i64 revenue = 0;
    i64 units = 0;
    i64 stock = 0;
};

struct Stats {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 top = 0;
    i64 outliers = 0;
};

class Registry {
public:
    Store *find(const std::string &sid);
    std::string add(Store store);
    bool remove(const std::string &sid);
    void reset();
    std::size_t count() const;
    std::vector<Store *> ordered();
    Totals totals() const;

private:
    std::unordered_map<std::string, Store> stores_;
};

class Journal {
public:
    void append(const Parsed &parsed);
    std::size_t size() const;
    std::vector<JournalEntry> rollback(int count);
    void clear();

private:
    std::vector<JournalEntry> entries_;
};

Parsed lex_parse_line(const std::string &line);
bool lex_parse_i64(const std::string &text, i64 low, i64 high, i64 &out);
bool lex_valid_id(const std::string &text);
bool lex_valid_sku(const std::string &text);

Store dom_make_store(const std::string &sid, const std::string &region, i64 cash);
Sku *dom_get_sku(Store &store, const std::string &name);
const Sku *dom_get_sku(const Store &store, const std::string &name);
void dom_add_stock(Store &store, const std::string &name, i64 qty, i64 unit_cost);
i64 dom_inventory_value(const Store &store);
i64 dom_stock_units(const Store &store);
i64 dom_net_profit(const Store &store);
i64 dom_demand_for(const Sku &item);
std::pair<i64, i64> dom_sell_day(Store &store);

Result ops_apply_mutation(Registry &reg, const Parsed &parsed,
                          Journal *journal, bool record);
bool ops_rebuild(Registry &reg, const std::vector<JournalEntry> &entries);

std::vector<std::string> srch_inventory_lines(const Store &store);
std::vector<std::string> srch_region_report(Registry &reg, const std::string &region);
std::vector<std::string> srch_rank_report(Registry &reg, int limit);
std::vector<std::string> srch_all_report(Registry &reg);

std::string met_store_line(const Store &store);
std::string met_total_line(Registry &reg);
Stats met_calculate_stats(Registry &reg);
std::string met_stats_line(Registry &reg);
} // namespace engine
#endif
