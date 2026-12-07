#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

constexpr int MAX_DISHES = 64;
constexpr int MAX_STAFF = 16;
constexpr int MAX_HISTORY = 64;
constexpr int UNIT_COST = 180;
constexpr int BASE_CAPACITY = 500;
constexpr int INT_LIMIT = 2147483647;

struct Dish {
    std::string name;
    int price;
    int units;
    int prep_ms;
    int plates;
    int revenue;
    int cost;
};

struct Staff {
    int id;
    int skill;
    int wage;
};

struct State {
    int cash;
    int stock;
    int tick;
    int revenue;
    int plates;
    int cost;
    std::vector<Dish> dishes;
    std::vector<Staff> staff;
};

struct History {
    std::vector<State> snaps;
};

struct Entry {
    std::string name;
    int net;
    int plates;
};

struct BestDish {
    bool found;
    std::string name;
    int net;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, int &out);
bool parse_name(const std::string &tok, std::string &out);

State new_state(int cash, int stock);
Dish *find_dish(State &state, const std::string &name);
Staff *find_staff(State &state, int id);
int total_capacity(const State &state);
int total_wages(const State &state);
State snapshot(const State &state);
void restore(State &state, const State &snap);

std::string add_dish(State &state, const std::vector<std::string> &args);
std::string add_staff(State &state, const std::vector<std::string> &args);
std::string buy(State &state, const std::vector<std::string> &args);
std::string serve(State &state, const std::vector<std::string> &args);
std::string drop_dish(State &state, const std::vector<std::string> &args);
std::string close_tick(State &state);

void record(State &state, History &hist);
void drop(History &hist);
int depth(const History &hist);
std::string undo_steps(State &state, History &hist, int steps);

std::vector<Entry> ranked_entries(const State &state);
std::vector<int> price_list(const State &state);
BestDish best_by_net(const State &state);
int count_active_staff(const State &state);
int menu_size(const State &state);

std::string rank_dishes(const State &state, int k);
int median_prices(std::vector<int> prices);
int mean_prices(const std::vector<int> &prices);
std::string build_stats(const State &state, int undo_depth);

#endif
