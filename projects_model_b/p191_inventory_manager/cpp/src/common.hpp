#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 MAX_MONEY = 1000000000LL;
constexpr i64 MAX_UNITS = 1000000LL;
constexpr int SKU_MAX = 32;
constexpr int MAX_LINE_FIELDS = 8;

enum class Status {
    Ok,
    Syntax,
    Number,
    Arg,
    Range,
    Dup,
    NotFound,
    Capacity,
    Funds,
    Rollback,
    State,
    Command,
};

class EngineError : public std::exception {
  public:
    explicit EngineError(Status status) : code_(status) {}
    Status status() const { return code_; }

  private:
    Status code_;
};

std::string statusCode(Status status);

struct LexRequest {
    std::string command;
    std::map<std::string, std::string> fields;

    bool has(const std::string &key) const;
    std::string get(const std::string &key) const;
};

bool parseRequest(const std::string &line, LexRequest &request);
i64 parseIntStrict(const std::string &text, i64 low, i64 high);
void validateFields(const std::map<std::string, std::string> &fields,
                    const std::vector<std::string> &allowed,
                    const std::vector<std::string> &required);

struct Item {
    std::string sku;
    i64 price = 0;
    i64 unit_cost = 0;
    i64 reorder = 0;
    i64 stock = 0;
    i64 received = 0;
    i64 sold = 0;
    i64 stockouts = 0;

    i64 value() const;
    Item clone() const;
};

std::string validateSku(const std::string &sku);
Item buildItem(const std::string &sku, i64 price, i64 cost, i64 reorder);
std::string stockStatus(const Item &item);
i64 weightedCost(i64 stock, i64 oldCost, i64 qty, i64 incomingCost);

struct State {
    i64 capacity = 0;
    i64 budget = 0;
    i64 cash = 0;
    i64 revenue = 0;
    i64 cogs = 0;
    i64 demand = 0;
    i64 filled = 0;
    i64 stockouts = 0;
    bool initialized = false;
};

struct Registry {
    std::unordered_map<std::string, Item> items;

    void add(const Item &item);
    Item *find(const std::string &sku);
    Item &get(const std::string &sku);
    void put(const Item &item);
    void remove(const std::string &sku);
    std::vector<Item> sortedItems() const;
    std::size_t count() const;
    i64 totalUnits() const;
    i64 totalValue() const;
    int lowCount() const;
    int outCount() const;
};

struct Snapshot {
    std::string sku;
    bool existed = false;
    Item item;
    i64 cash = 0;
    i64 revenue = 0;
    i64 cogs = 0;
    i64 demand = 0;
    i64 filled = 0;
    i64 stockouts = 0;
};

class OperationEngine;

struct Journal {
    std::vector<Snapshot> entries;

    void clear();
    std::size_t size() const;
    void record(const State &state, const Item *item, const std::string &sku);
    void rollback(OperationEngine &engine, i64 steps);
};

struct SellResult {
    Item item;
    i64 filled = 0;
    i64 shortfall = 0;
    i64 earned = 0;
};

class OperationEngine {
  public:
    State state;
    Registry registry;
    Journal journal;

    OperationEngine();
    void reset(i64 capacity, i64 budget);
    void ensureActive() const;
    Item add(const std::string &sku, i64 price, i64 cost, i64 reorder);
    Item receive(const std::string &sku, i64 qty, const i64 *unitCost);
    SellResult sell(const std::string &sku, i64 qty, const i64 *price);
    std::size_t rollback(i64 steps);
};

struct Summary {
    i64 skus = 0;
    i64 units = 0;
    i64 value = 0;
    i64 cash = 0;
    i64 revenue = 0;
    i64 cogs = 0;
    i64 profit = 0;
    i64 demand = 0;
    i64 filled = 0;
    i64 stockouts = 0;
    i64 fillBps = 0;
    i64 turnoverBps = 0;
    i64 avgStock = 0;
    i64 medianStock = 0;
    i64 p90Stock = 0;
    i64 low = 0;
    i64 out = 0;
};

i64 serviceScore(const Item &item);
i64 medianLower(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, int pct);
Summary evaluate(const Registry &registry, const State &state);
std::string reportLine(const Summary &summary);

std::vector<Item> filterItems(const Registry &registry, i64 minStock,
                              i64 maxStock, const std::string &sortKey,
                              std::size_t top);
std::vector<std::pair<i64, const Item *>> leaderboard(const Registry &registry,
                                                      std::size_t top);

}  // namespace engine
