#pragma once

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok,
    BadArg,
    NotFound,
    Empty,
    Exists,
    Capital,
    State,
    History,
    Range,
    Limit
};

struct Fault {
    Status status;
    std::string code;
    Fault(Status status_value, std::string code_value)
        : status(status_value), code(std::move(code_value)) {}
};

constexpr i64 CAPITAL_MAX = 1000000000000000LL;
constexpr i64 PRICE_MAX = 1000000LL;
constexpr i64 STOCK_MAX = 100000LL;
constexpr i64 REPUTATION_MAX = 10000LL;
constexpr i64 PRODUCT_MAX = 200LL;

struct Product {
    std::string sku;
    i64 price = 0;
    i64 cost = 0;
    i64 stock = 0;
    i64 sold = 0;
    i64 revenue = 0;
    i64 margin = 0;
};

struct StoreState {
    i64 capital = 0;
    i64 reputation = 0;
    i64 tick = 0;
    bool initialized = false;
    std::unordered_map<std::string, Product> products;
};

i64 clamp_int(i64 value, i64 low, i64 high);
i64 trunc_div(i64 value, i64 divisor);
i64 inventory_value(const std::unordered_map<std::string, Product>& products);
i64 equity_value(const StoreState& state);
Product build_product(const std::string& sku, i64 price, i64 cost, i64 stock);
void validate_bounds(i64 price, i64 cost, i64 stock);

struct ParsedCommand {
    std::string command;
    std::unordered_map<std::string, std::string> fields;
    bool stop = false;
};

ParsedCommand parse_command_line(const std::string& line);
i64 decode_nonnegative(const std::string& text);
std::string decode_sku(const std::string& text);
void require_keys(const std::unordered_map<std::string, std::string>& fields,
                  const std::vector<std::string>& required);
void allow_only(const std::unordered_map<std::string, std::string>& fields,
                const std::vector<std::string>& allowed);

class Registry {
  public:
    explicit Registry(StoreState& state);
    void attach(StoreState& state);
    i64 count() const;
    bool has(const std::string& sku) const;
    Product& get(const std::string& sku);
    Product& add(const std::string& sku, i64 price, i64 cost, i64 stock);
    std::vector<Product*> sorted_products();
    i64 inventory_value() const;

  private:
    StoreState* state_;
};

class JournalLog {
  public:
    JournalLog();
    void reset(const StoreState& state, const std::string& label);
    void record(const StoreState& state, const std::string& label);
    i64 depth() const;
    StoreState rollback(i64 steps);
    i64 events() const;

  private:
    std::vector<StoreState> states_;
    std::vector<std::string> labels_;
    i64 events_;
};

struct StepResult {
    i64 ticks = 0;
    i64 sold = 0;
    i64 revenue = 0;
    i64 margin = 0;
    i64 stockouts = 0;
};

struct Summary {
    i64 tick = 0;
    i64 products = 0;
    i64 capital = 0;
    i64 inventory = 0;
    i64 equity = 0;
    i64 reputation = 0;
    i64 history = 0;
    i64 events = 0;
};

class OperationEngine {
  public:
    OperationEngine();
    const StoreState& state() const;
    void ensure_active() const;
    StoreState& initialize(i64 capital, i64 reputation);
    Product& open_product(const std::string& sku, i64 price, i64 cost, i64 stock);
    Product& update_product(const std::string& sku, i64 price, bool set_price,
                            i64 stock, bool set_stock);
    StepResult step(i64 ticks);
    StoreState& rollback(i64 steps);
    Summary summarize() const;

  private:
    i64 demand_for(const Product& item, i64 reputation) const;
    StoreState state_;
    Registry registry_;
    JournalLog journal_;
};

struct FilterCriteria {
    i64 min_price = 0;
    i64 max_price = 1000000000000000LL;
    i64 min_stock = 0;
    i64 max_stock = 1000000000000000LL;
    std::string sort = "sku";
    i64 limit = 10;
};

FilterCriteria parse_filter(const std::unordered_map<std::string, std::string>& fields);
std::vector<const Product*> filter_products(const StoreState& state,
                                            const FilterCriteria& criteria,
                                            i64& matched);
std::vector<const Product*> top_products(const StoreState& state, i64 count);

struct Kpis {
    i64 avg_price = 0;
    i64 median_price = 0;
    i64 avg_stock = 0;
    i64 margin_bps = 0;
    i64 revenue = 0;
    i64 margin = 0;
    i64 sold = 0;
};

Kpis calculate_kpis(const StoreState& state);
std::vector<std::string> render_filter(i64 matched,
                                       const std::vector<const Product*>& rows);
std::vector<std::string> render_report(const Summary& summary, const Kpis& kpis,
                                       const std::vector<const Product*>& top);

std::vector<std::string> handle_command(
    OperationEngine& engine, const std::string& command,
    const std::unordered_map<std::string, std::string>& fields);
}  // namespace engine
