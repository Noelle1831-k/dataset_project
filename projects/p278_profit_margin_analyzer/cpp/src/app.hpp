#pragma once

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

constexpr long long MAX_MONEY = 1000000000LL;
constexpr std::size_t MAX_ID_LEN = 24;
constexpr std::size_t MAX_NAME_LEN = 32;

struct Product {
    std::string pid;
    std::string name;
    long long revenue;
    long long cost;
    std::string category;

    long long profit() const;
    long long margin() const;
};

struct Snapshot {
    std::string pid;
    std::string name;
    long long revenue;
    long long cost;
    std::string category;

    bool valid;
    Snapshot();
    explicit Snapshot(const Product &product);
};

struct Store {
    std::map<std::string, Product> items;

    bool add(const Product &product);
    Product *get(const std::string &pid);
    const Product *get(const std::string &pid) const;
    bool remove(const std::string &pid, Product &removed);
    void replace(const Snapshot &snapshot);
    void restore(const Snapshot &snapshot);
    std::vector<Product> values() const;
    std::size_t count() const;
};

struct HistoryEntry {
    std::string operation;
    Snapshot snapshot;
};

struct History {
    std::size_t limit;
    std::vector<HistoryEntry> stack;

    explicit History(std::size_t max_entries = 256);
    void record(const std::string &operation, const Snapshot &snapshot);
    bool undo(Store &store, std::string &operation, std::string &pid);
};

struct ParsedCommand {
    bool present;
    std::string name;
    std::vector<std::string> args;

    ParsedCommand();
};

struct AggregateStats {
    std::size_t count;
    long long revenue;
    long long cost;
    long long profit;
    long long margin;
    long long avg_revenue;
    long long avg_cost;
    long long avg_profit;
    std::string best;
    std::string worst;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_signed_int(const std::string &text, long long &value);
bool parse_money(const std::string &text, long long minimum, long long &value);
bool parse_positive_int(const std::string &text, long long &value);
bool valid_id(const std::string &text);
bool valid_category(const std::string &text);
bool valid_name(const std::string &text);
ParsedCommand parse_command(const std::string &line);

long long trunc_div(long long numerator, long long denominator);
long long margin_bp(long long revenue, long long cost);

std::string add_product(Store &store, History &history, const std::vector<std::string> &args);
std::string update_product(Store &store, History &history, const std::vector<std::string> &args);
std::string delete_product(Store &store, History &history, const std::vector<std::string> &args);
std::string perform_undo(Store &store, History &history);

std::vector<Product> select_products(const Store &store, const std::string &category);
std::string format_item(const Product &product);
std::vector<std::string> list_products(const Store &store, const std::string &category);

std::vector<Product> order_products(const Store &store, const std::string &category);
std::vector<Product> rank_products(const Store &store, const std::string &category, long long limit);
std::vector<std::string> rank_lines(const Store &store, const std::string &category, long long limit);

AggregateStats aggregate(const Store &store, const std::string &category);
std::vector<std::string> report_lines(const Store &store, const std::string &category);

std::vector<std::string> dispatch_line(Store &store, History &history, const std::string &line);
int run_cli(std::istream &input, std::ostream &output);
