#ifndef QUICKBITE_APP_HPP
#define QUICKBITE_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Restaurant {
    std::string rid;
    std::string name;
    std::string cuisine;
    int rating_bp;
    int capacity;
};

struct Dish {
    std::string did;
    std::string rid;
    std::string name;
    int price;
    int score;
    int prep;
};

struct User {
    std::string uid;
    std::string name;
    std::string cuisine;
    int budget;
};

struct Order {
    std::string oid;
    std::string uid;
    std::string did;
    std::string rid;
    int qty;
    std::string mode;
    int subtotal;
    int fee;
    int total;
};

struct Store {
    std::vector<Restaurant> restaurants;
    std::vector<Dish> dishes;
    std::vector<User> users;
    std::vector<Order> orders;
    int orders_placed;
    int orders_cancelled;
    Store();
    Restaurant *restaurant(const std::string &rid);
    Dish *dish(const std::string &did);
    User *user(const std::string &uid);
    Order *order(const std::string &oid);
    int active_at(const std::string &rid);
    std::vector<Order> orders_of_dish(const std::string &did);
    std::vector<Order> orders_of_user(const std::string &uid);
    bool drop_order(const std::string &oid);
    int totals();
};

struct NumCheck {
    bool ok;
    int value;
    std::string err;
};

struct MutResult {
    bool ok;
    std::string err;
    std::string line;
    bool has_payload;
    Order payload;
};

struct RecommendRow {
    Dish dish;
    int total;
};

struct KitPick {
    Dish dish;
    int qty;
    int line_total;
};

struct KitPlan {
    std::vector<KitPick> picks;
    int spend;
    int score_sum;
};

struct JournalEntry {
    std::string kind;
    std::string id;
    bool has_payload;
    Order payload;
};

struct History {
    std::vector<JournalEntry> entries;
    History();
    void record(const std::string &kind, const std::string &id, const Order *payload);
    int size();
    std::string undo(Store &store, std::string &line);
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_token(const std::string &tok);
bool read_int(const std::string &tok, long long &out);
NumCheck check_int(const std::string &tok, int low, int high);
bool check_mode(const std::string &tok, std::string &out);
bool arity(const std::vector<std::string> &tokens, std::size_t low, std::size_t high);

MutResult add_restaurant(Store &store, const std::vector<std::string> &tokens);
MutResult add_dish(Store &store, const std::vector<std::string> &tokens);
MutResult add_user(Store &store, const std::vector<std::string> &tokens);
MutResult place_order(Store &store, const std::vector<std::string> &tokens);
MutResult cancel_order(Store &store, const std::vector<std::string> &tokens);

int wallet_points(int price, int budget);
int speed_points(int prep);
std::string cuisine_of(Store &store, const Dish &dish);
int recommend_score(Store &store, const User &user, const Dish &dish);
bool better_menu(const Dish &left, const Dish &right);
bool better_kit(const Dish &left, const Dish &right);
bool better_recommend(const RecommendRow &left, const RecommendRow &right);
std::vector<Dish> stable_dishes(const std::vector<Dish> &items,
                                bool (*better)(const Dish &, const Dish &));
std::vector<RecommendRow> rank_recommend(Store &store, const User &user,
                                         const std::vector<Dish> &dishes);
KitPlan plan_kit(Store &store, int weeks, int budget);

std::vector<std::string> menu_lines(Store &store, const std::string &rid, int max_price, int limit);
std::vector<std::string> recommend_lines(Store &store, const User &user, int k);
std::vector<std::string> kit_lines(Store &store, int weeks, int budget);

std::string top_restaurant(Store &store);
std::string top_dish(Store &store);
std::vector<std::string> stats_lines(Store &store, History &journal);

#endif
