#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

constexpr long long MAX_PRICE = 100000;
constexpr long long MAX_COST = 100000;
constexpr long long MAX_QTY = 5000;
constexpr long long MAX_DAYS = 30;
constexpr long long MAX_WAGE = 5000;
constexpr long long MAX_STAFF = 6;
constexpr long long MAX_CASH = 100000000;
constexpr long long MAX_CAPACITY = 10000;
constexpr long long MAX_RANK = 20;
constexpr std::size_t MAX_DEPTH = 100;

struct Sku {
    std::string id;
    long long qty;
    long long cost;
    long long price;
    long long sold;
    long long revenue;
    long long cogs;
    long long stockouts;
};

struct GameState {
    bool ready;
    long long day;
    long long cash;
    long long capacity;
    long long reputation;
    long long units_sold;
    long long revenue;
    long long cogs;
    long long wages;
    long long lost;
    long long stockouts;
    std::map<std::string, Sku> skus;
    std::map<std::string, long long> staff;

    GameState();
    void reset(long long start_cash, long long shelf_capacity);
};

struct Snapshot {
    bool ready;
    long long day;
    long long cash;
    long long capacity;
    long long reputation;
    long long units_sold;
    long long revenue;
    long long cogs;
    long long wages;
    long long lost;
    long long stockouts;
    std::map<std::string, Sku> skus;
    std::map<std::string, long long> staff;
};

class History {
public:
    void clear();
    void push(const Snapshot &snap);
    bool undo(GameState &state);
    std::size_t depth() const;

private:
    std::vector<Snapshot> stack_;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long &out);
bool in_range(long long value, long long low, long long high);
bool valid_id(const std::string &tok);
std::string upper_copy(const std::string &text);

Sku *find_sku(GameState &state, const std::string &sku_id);
Sku make_sku(const std::string &sku_id);
long long used_capacity(const GameState &state);
long long staff_count(const GameState &state);
long long total_wages(const GameState &state);
Snapshot snapshot(const GameState &state);
void restore(GameState &state, const Snapshot &snap);

std::string stock(GameState &state, const std::string &sku_id, long long qty, long long unit_cost);
std::string set_price(GameState &state, const std::string &sku_id, long long price);
std::string staff(GameState &state, const std::string &emp_id, long long wage);

std::string sku_line(const Sku &sku);
std::string state_line(const GameState &state, long long used);
std::vector<std::string> state_report(const GameState &state);
std::vector<std::string> sku_list(const GameState &state);
bool query_sku(const GameState &state, const std::string &sku_id, std::string &out);

std::vector<std::string> rank_skus(const GameState &state, long long k);

long long demand_for(const GameState &state, const Sku &sku, long long reputation);
std::string advance(GameState &state, long long days);
std::string stats(const GameState &state);

#endif
