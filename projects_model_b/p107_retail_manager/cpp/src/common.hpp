#pragma once
#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;

constexpr i64 MAX_CASH = 1000000000LL;
constexpr i64 MAX_CAPACITY = 100000LL;
constexpr i64 MAX_STAFF = 100LL;
constexpr i64 MAX_UNIT_VALUE = 100000LL;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CliError : public std::runtime_error {
    std::string code;
    Status status;
    explicit CliError(const std::string &value, Status kind = Status::BadArg)
        : std::runtime_error(value), code(value), status(kind) {}
};

struct Command {
    std::string name;
    Args args;
};

struct Product {
    std::string sku;
    i64 qty = 0;
    i64 cost = 0;
    i64 price = 0;
    Product() = default;
    Product(std::string key, i64 amount, i64 unitCost, i64 unitPrice)
        : sku(std::move(key)), qty(amount), cost(unitCost), price(unitPrice) {}
};

struct StoreState {
    bool ready = false;
    i64 cash = 0;
    i64 capacity = 0;
    i64 staff = 0;
    i64 day = 0;
    i64 revenue = 0;
    i64 expense = 0;
    i64 unitsSold = 0;
    std::map<std::string, i64> soldBySku;
    StoreState() = default;
    StoreState(i64 funds, i64 shelves, i64 employees)
        : cash(funds), capacity(shelves), staff(employees) {}
    StoreState clone() const;
    i64 profit() const { return revenue - expense; }
};

class ProductRegistry {
public:
    ProductRegistry clone() const;
    Product *find(const std::string &sku);
    const Product *find(const std::string &sku) const;
    void put(const Product &product);
    i64 totalStock() const;
    std::vector<Product> products() const;
    Product restock(const std::string &sku, i64 qty, i64 cost, i64 price);
private:
    std::map<std::string, Product> items_;
};

struct Snapshot {
    StoreState state;
    ProductRegistry registry;
};

class JournalLog {
public:
    void reset(const StoreState &state, const ProductRegistry &registry);
    void commit(const StoreState &state, const ProductRegistry &registry);
    Snapshot rollback(i64 steps);
    i64 cursor() const { return cursor_; }
private:
    std::vector<Snapshot> snapshots_;
    i64 cursor_ = -1;
};

class OperationEngine {
public:
    StoreState state;
    ProductRegistry registry;
    void requireReady();
    std::string initialize(i64 cash, i64 capacity, i64 staff);
    std::string stock(const std::string &sku, i64 qty, i64 cost, i64 price);
    std::vector<std::string> tick(i64 demand, i64 staff, i64 marketing);
    std::string rollback(i64 steps);
private:
    JournalLog journal_;
};

struct SearchRow {
    std::string sku;
    i64 price = 0;
    i64 stock = 0;
    i64 sold = 0;
};

struct SearchResult {
    i64 count = 0;
    std::vector<SearchRow> rows;
};

struct Report {
    i64 day = 0;
    i64 cash = 0;
    i64 stock = 0;
    i64 revenue = 0;
    i64 profit = 0;
    i64 margin = 0;
    i64 sold = 0;
    i64 median = 0;
    std::string top = "-";
};

Command parseLine(const std::string &line);
i64 decodeInt(const Args &args, const std::string &key, i64 low, i64 high);
i64 decodeOptionalInt(const Args &args, const std::string &key, i64 fallback, i64 low, i64 high);
void validateKeys(const Args &args, const std::vector<std::string> &required,
                  const std::vector<std::string> &optional);
std::string decodeChoice(const Args &args, const std::string &key,
                         const std::vector<std::string> &choices, const std::string &fallback);
bool validSku(const std::string &sku);
i64 truncDiv(i64 numerator, i64 denominator);
SearchResult scanCatalog(const std::vector<Product> &products, const std::map<std::string, i64> &soldBySku,
                         i64 minPrice, i64 maxPrice, const std::string &sortKey,
                         const std::string &order, i64 limit);
bool rowBefore(const SearchRow &left, const SearchRow &right, const std::string &sortKey,
               const std::string &order);
Report computeReport(const StoreState &state, const ProductRegistry &registry);
std::string renderReport(const StoreState &state, const ProductRegistry &registry);
std::vector<std::string> renderFilter(const SearchResult &result);
}
