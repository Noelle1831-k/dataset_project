#ifndef SHOPPING_COMMON_HPP
#define SHOPPING_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Fields = std::unordered_map<std::string, std::string>;

enum class Status { Ok, Syntax, BadArg, Dup, NotFound, Empty, Command };

struct ProtocolError : std::exception {
    Status code;
    explicit ProtocolError(Status value) : code(value) {}
    const char *what() const noexcept override { return "protocol error"; }
};

struct Item {
    std::string id;
    std::string name;
    std::string cat;
    i64 qty = 0;
    i64 cents = 0;
    i64 priority = 0;
    i64 spend() const { return qty * cents; }
    i64 value() const { return qty * priority; }
    i64 efficiency() const { return (value() * 10000) / (spend() + 1); }
};

struct Lexed {
    std::string command;
    bool empty = true;
    Fields fields;
};

struct Counters {
    i64 qty = 0;
    i64 spend = 0;
    i64 value = 0;
};

struct Registry {
    std::unordered_map<std::string, Item> rows;
    bool has(const std::string &id) const;
    void add(const Item &item);
    Item get(const std::string &id) const;
    void put(const Item &item);
    void remove(const std::string &id);
    std::size_t size() const;
    std::unordered_map<std::string, Item> snapshot() const;
    void restore(const std::unordered_map<std::string, Item> &state);
    std::vector<Item> list() const;
    Counters counters() const;
};

struct Journal {
    std::vector<std::unordered_map<std::string, Item>> frames;
    void record(const std::unordered_map<std::string, Item> &state);
    std::size_t size() const;
    std::pair<std::unordered_map<std::string, Item>, int> rollback(i64 steps);
};

struct OperationEngine {
    Registry &registry;
    Journal &journal;
    OperationEngine(Registry &reg, Journal &log) : registry(reg), journal(log) {}
    std::vector<std::string> add(const Fields &fields) const;
    std::vector<std::string> update(const Fields &fields) const;
    std::vector<std::string> remove(const Fields &fields) const;
    std::vector<std::string> plan(const Fields &fields) const;
    std::vector<std::string> filter(const Fields &fields) const;
    std::vector<std::string> report() const;
    std::vector<std::string> rollback(const Fields &fields) const;
};

struct PlanResult {
    std::vector<Item> selected;
    i64 spend = 0;
    i64 value = 0;
};

std::string statusCode(Status status);
Lexed lexLine(const std::string &line);
bool hasField(const Fields &fields, const std::string &key);
i64 decodeInt(const Fields &fields, const std::string &key, i64 fallback);
std::string fieldToken(const Fields &fields, const std::string &key);
void allowedKeys(const Fields &fields, std::initializer_list<std::string> names);

Item buildItem(const Fields &fields);
Item updateItem(const Item &item, const Fields &fields);
std::string requireId(const Fields &fields);

std::vector<Item> filterItems(const std::vector<Item> &rows,
                              const std::string &cat, i64 low, i64 high);
PlanResult planCandidates(const std::vector<Item> &rows, i64 budget);
std::vector<std::string> topValueIds(const std::vector<Item> &rows, std::size_t limit);
std::vector<std::string> reportLines(const Registry &registry);

}  // namespace engine

#endif
