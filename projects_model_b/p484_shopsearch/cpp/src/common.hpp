#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

struct ProtocolError : std::runtime_error {
    std::string code;
    ProtocolError(std::string code_value, const std::string &message)
        : std::runtime_error(message), code(std::move(code_value)) {}
};

struct Product {
    std::string pid;
    std::string name;
    std::string category;
    i64 price = 0;
    i64 stock = 0;
    i64 rating = 0;
};

struct NumericFields {
    i64 price = 0;
    i64 stock = 0;
    i64 rating = 0;
};

struct SearchQuery {
    std::optional<std::string> category;
    i64 min_price = 0;
    i64 max_price = 100000000;
    i64 min_rating = 0;
    std::string sort = "id";
    i64 limit = 100;
};

using Snapshot = std::unordered_map<std::string, Product>;

class Registry {
public:
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    void add(const Product &product);
    void put(const Product &product);
    void remove(const std::string &pid);
    const Product *get(const std::string &pid) const;
    std::vector<Product> all() const;
    std::size_t count() const;
    std::size_t in_stock_count() const;
    i64 total_inventory_value() const;

private:
    std::unordered_map<std::string, Product> items_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t capacity = 100);
    void capture(const Snapshot &state);
    std::pair<i64, i64> undo(Registry &registry, i64 steps);
    std::size_t depth() const;

private:
    std::deque<Snapshot> states_;
    std::size_t capacity_;
};

class OperationEngine {
public:
    OperationEngine();
    std::string register_product(const std::vector<std::string> &args);
    std::string update_product(const std::vector<std::string> &args);
    std::string remove_product(const std::vector<std::string> &args);
    std::pair<i64, i64> rollback(const std::vector<std::string> &args);
    Registry registry;
    JournalLog journal;
};

std::vector<std::string> tokenize(const std::string &line);
std::string parse_word(const std::string &text, std::size_t maximum = 24);
i64 parse_int(const std::string &text, i64 low, i64 high);
std::string parse_enum(const std::string &text, const std::vector<std::string> &allowed);
std::pair<std::string, std::string> parse_option(
    const std::string &token, const std::vector<std::string> &allowed);

Product build_product(const std::vector<std::string> &args);
NumericFields numeric_fields(const std::vector<std::string> &args);

std::vector<std::string> run_search(const Registry &registry,
                                    const std::vector<std::string> &args);
std::vector<std::string> run_leaderboard(const Registry &registry,
                                         const std::vector<std::string> &args);
std::vector<std::string> render_report(const std::vector<Product> &products);
}  // namespace engine
