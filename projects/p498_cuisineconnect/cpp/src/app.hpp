#ifndef CUISINE_APP_HPP
#define CUISINE_APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct CommandError {
    std::string code;
};

struct Restaurant {
    int id;
    std::string name;
    int capacity;
    int prep;
};

struct Dish {
    int id;
    int rid;
    std::string name;
    int price;
    int prep;
    std::string diet;
};

struct Order {
    int id;
    int rid;
    int slot;
    std::string mode;
    std::vector<std::pair<int, int> > lines;
    std::vector<std::string> customs;
    std::string status;
};

struct Store {
    std::map<int, Restaurant> restaurants;
    std::map<int, Dish> dishes;
    std::map<int, Order> orders;
};

struct Frame {
    std::string kind;
    int target;
    bool has_snapshot;
    Order snapshot;
};

struct History {
    std::vector<Frame> frames;
};

struct RankRow {
    int dish_id;
    int units;
    int money;
};

extern const char *CUSTOM_NAMES[4];
extern const int CUSTOM_CENTS[4];
extern const int CUSTOM_PREP[4];
extern const int MAX_CUSTOMS;
extern const int MAX_LINES;
extern const int FEE_NUM;
extern const int FEE_DEN;
extern const int PREP_FLOOR;

int custom_index(const std::string &code);
bool valid_diet(const std::string &diet);
bool valid_mode(const std::string &mode);

std::vector<std::string> tokenize(const std::string &line);
int parse_int(const std::string &tok);
int parse_bounded(const std::string &tok, int low, int high);
void parse_arity(const std::vector<std::string> &tokens, size_t count);
std::string parse_name(const std::string &tok);
std::string parse_enum(const std::string &tok, const std::vector<std::string> &allowed);
std::pair<int, int> parse_pair(const std::string &tok);
int parse_slot(const std::string &tok);
std::string parse_status_filter(const std::string &tok);

std::vector<Dish> sorted_dishes(Store &store, int rid);
std::vector<Order> sorted_orders(Store &store);
int slot_load(Store &store, int rid, int slot, int skip_oid);
void dish_revenue(Store &store, int rid, std::map<int, int> &units, std::map<int, int> &money);

int order_units(const Order &order);
int custom_cents(const Order &order);
int custom_prep_sum(const Order &order);
int order_subtotal(Store &store, const Order &order);
int order_fee(Store &store, const Order &order);
int order_total(Store &store, const Order &order);
int order_prep(Store &store, const Order &order);

void add_restaurant(Store &store, History &history, int rid, const std::string &name,
                    int capacity, int prep);
void add_dish(Store &store, History &history, int did, int rid, const std::string &name,
              int price, int prep, const std::string &diet);
void add_order(Store &store, History &history, int oid, int rid, int slot,
               const std::string &mode, const std::vector<std::pair<int, int> > &pairs);
void apply_custom(Store &store, History &history, int oid, const std::string &code);
void schedule(Store &store, History &history, int oid, int slot);
void cancel(Store &store, History &history, int oid);

void history_push(History &history, const std::string &kind, int target, const Order *snapshot);
std::pair<std::string, int> history_undo(History &history, Store &store);

std::vector<std::string> menu_report(Store &store, int rid);
std::vector<std::string> orders_report(Store &store, int rid, const std::string &status);

std::vector<RankRow> rank_rows(Store &store, int rid, std::map<int, int> &net);
std::vector<std::string> rank_report(Store &store, int rid, int k);

int median_of(std::vector<int> values);
std::pair<int, int> peak_slot(const std::vector<Order> &orders);
std::vector<std::string> stats_report(Store &store, int rid, bool scoped);

int run_engine();

#endif
