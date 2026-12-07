#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Active, Cancelled };
const char *status_text(Status status);

struct Dish {
    std::string did;
    std::string rest;
    i64 price;
    i64 prep;
    std::vector<std::string> tags;
};

struct Order {
    std::string oid;
    std::string did;
    i64 qty;
    std::string mode;
    i64 slot;
    std::string note;
    Status status;
};

struct Counts { i64 dishes; i64 orders; i64 active; i64 cancelled; };
struct OrderHit { Order order; i64 total; };
struct RegistryState {
    std::unordered_map<std::string, Dish> dishes;
    std::unordered_map<std::string, Order> orders;
};

class EngineError : public std::exception {
public:
    explicit EngineError(std::string value) : code_(std::move(value)) {}
    const char *what() const noexcept override { return code_.c_str(); }
    std::string code() const { return code_; }
private:
    std::string code_;
};

struct Command { std::string name; Args args; };

class Registry {
public:
    std::unordered_map<std::string, Dish> dishes;
    std::unordered_map<std::string, Order> orders;
    void add_dish(const Dish &dish);
    void add_order(const Order &order);
    Dish get_dish(const std::string &did) const;
    Order get_order(const std::string &oid) const;
    void put_order(const Order &order);
    std::vector<Dish> dish_list() const;
    std::vector<Order> order_list() const;
    std::vector<Order> active_orders() const;
    Counts counts() const;
    RegistryState snapshot() const;
    void restore(const RegistryState &state);
};

class Journal {
public:
    void record(const std::string &label, const RegistryState &state);
    std::size_t size() const;
    bool empty() const;
    std::pair<std::string, RegistryState> rollback(i64 steps);
private:
    struct Entry { std::string label; RegistryState state; };
    std::deque<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal) : registry_(registry), journal_(journal) {}
    std::vector<std::string> register_dish(const Args &args);
    std::vector<std::string> order(const Args &args);
    std::vector<std::string> modify(const Args &args);
    std::vector<std::string> cancel(const Args &args);
    std::vector<std::string> rollback(const Args &args);
    Registry &registry() { return registry_; }
private:
    Registry &registry_;
    Journal &journal_;
};

std::optional<Command> tokenize(const std::string &line);
i64 parse_int_arg(const Args &args, const std::string &key, std::optional<i64> minimum = std::nullopt,
                  std::optional<i64> maximum = std::nullopt, bool required = false, i64 fallback = 0);
std::string parse_choice(const Args &args, const std::string &key, const std::set<std::string> &choices,
                         const std::optional<std::string> &fallback = std::nullopt);
std::vector<std::string> parse_csv(const Args &args, const std::string &key);
void reject_unknown(const Args &args, const std::set<std::string> &allowed);
std::string lower_copy(const std::string &value);

std::string validate_id(const std::string &value);
std::vector<std::string> normalize_tags(const std::vector<std::string> &parts);
Dish make_dish(const std::string &did, const std::string &rest, i64 price, i64 prep,
               const std::vector<std::string> &tag_parts);
void check_slot(const Dish &dish, const std::string &mode, i64 slot);
std::string check_note(const std::string &note);
Order make_order(const std::string &oid, const Dish &dish, i64 qty, const std::string &mode,
                 i64 slot, const std::string &note);
Order modify_order(const Order &order, const Dish &dish, i64 qty, const std::string &mode,
                   i64 slot, const std::string &note);
i64 total_of(const Order &order, const Dish &dish);

std::vector<Dish> filter_dishes(const Registry &registry, const Args &args);
std::vector<OrderHit> filter_orders(const Registry &registry, const Args &args);
std::vector<std::string> build_report(const Registry &registry, i64 top);
std::string render_dish(const Dish &dish);
std::string render_order(const Order &order, const Dish &dish, i64 total);
void dispatch(OperationEngine &engine, const std::string &command, const Args &args,
              std::vector<std::string> &output);
}
