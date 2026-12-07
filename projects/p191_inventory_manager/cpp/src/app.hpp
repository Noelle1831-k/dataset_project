#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace app {

constexpr long long MAX_ABS = 1000000000LL;

extern const char *const ERR_ARGS;
extern const char *const ERR_RANGE;
extern const char *const ERR_SKU;
extern const char *const ERR_STATE;
extern const char *const ERR_CASH;
extern const char *const ERR_CAPACITY;
extern const char *const ERR_NOENT;
extern const char *const ERR_UNDO;
extern const char *const ERR_CMD;

struct Sku {
    std::string name;
    long long on_hand;
    long long avg_cost;
    long long sold;
    long long revenue;
    long long stockouts;
    long long demand;
    explicit Sku(const std::string &label);
};

struct Snapshot {
    long long cash;
    long long capacity;
    long long tick;
    long long holding;
    long long cogs;
    std::vector<Sku> skus;
};

struct State {
    bool ready;
    long long cash;
    long long capacity;
    long long tick;
    long long holding;
    long long cogs;
    std::vector<Sku> skus;
    std::vector<Snapshot> history;
    State();
};

struct Totals {
    long long revenue;
    long long sold;
    long long demand;
    long long stockouts;
};

struct Ratios {
    long long stock_bps;
    long long turn_bps;
    long long onhand;
};



std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, long long &value);
bool int_arg(const std::vector<std::string> &tokens, std::size_t index, long long &value);
bool valid_sku(const std::string &text);

Sku *find_sku(State &state, const std::string &name);
Sku *ensure_sku(State &state, const std::string &name);
long long total_onhand(const State &state);
std::size_t sku_count(const State &state);
void accrue_holding(State &state);

Snapshot capture(const State &state);
void push(State &state);
void apply_snapshot(State &state, const Snapshot &snap);
std::string cmd_undo(State &state, const std::vector<std::string> &tokens);

std::string cmd_buy(State &state, const std::vector<std::string> &tokens);
std::string cmd_sell(State &state, const std::vector<std::string> &tokens);

std::string cmd_query(State &state, const std::vector<std::string> &tokens);

bool compare_rows(const Sku *a, const Sku *b);
std::vector<const Sku *> order(const State &state);
std::vector<const Sku *> top_k(const State &state, long long k);
std::string cmd_rank(State &state, const std::vector<std::string> &tokens);

long long median_cost(const State &state);
Totals totals(const State &state);
Ratios ratios(const State &state);
std::string cmd_stats(State &state, const std::vector<std::string> &tokens);

std::string do_init(State &state, const std::vector<std::string> &tokens);
std::string dispatch(State &state, const std::vector<std::string> &tokens);
int run(std::istream &input);

}  // namespace app
