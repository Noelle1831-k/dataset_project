#ifndef QUICKBITE_APP_H
#define QUICKBITE_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 2048
#define MAX_TOKEN_LEN 24
#define MAX_LINE 160
#define MAX_LINES 64
#define MAX_TOKENS 12

typedef struct {
    char rid[32];
    char name[32];
    char cuisine[32];
    int rating_bp;
    int capacity;
} Restaurant;

typedef struct {
    char did[32];
    char rid[32];
    char name[32];
    int price;
    int score;
    int prep;
} Dish;

typedef struct {
    char uid[32];
    char name[32];
    char cuisine[32];
    int budget;
} User;

typedef struct {
    char oid[32];
    char uid[32];
    char did[32];
    char rid[32];
    int qty;
    char mode[16];
    int subtotal;
    int fee;
    int total;
} Order;

typedef struct {
    Restaurant restaurants[MAX_ITEMS];
    int restaurant_count;
    Dish dishes[MAX_ITEMS];
    int dish_count;
    User users[MAX_ITEMS];
    int user_count;
    Order orders[MAX_ITEMS];
    int order_count;
    int orders_placed;
    int orders_cancelled;
} Store;

typedef struct {
    int ok;
    const char *err;
    char line[MAX_LINE];
    int has_payload;
    Order payload;
} MutResult;

typedef struct {
    char kind[16];
    char id[32];
    int has_payload;
    Order payload;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_ITEMS];
    int count;
} History;

int tokenize(char *line, char **tokens, int max_tokens);
bool valid_token(const char *tok);
bool read_int(const char *tok, long long *out);
const char *check_int(const char *tok, int low, int high, int *value);
bool check_mode(const char *tok, char *out, size_t cap);
bool arity(int count, int low, int high);

void store_init(Store *store);
Restaurant *store_restaurant(Store *store, const char *rid);
Dish *store_dish(Store *store, const char *did);
User *store_user(Store *store, const char *uid);
Order *store_order(Store *store, const char *oid);
int store_active_at(Store *store, const char *rid);
int store_orders_of_dish(Store *store, const char *did);
int store_orders_of_user(Store *store, const char *uid);
bool store_drop_order(Store *store, const char *oid);
int store_totals(Store *store);

MutResult add_restaurant(Store *store, char **tokens);
MutResult add_dish(Store *store, char **tokens);
MutResult add_user(Store *store, char **tokens);
MutResult place_order(Store *store, char **tokens);
MutResult cancel_order(Store *store, char **tokens);

void history_init(History *history);
void history_record(History *history, const char *kind, const char *id, const Order *payload);
int history_size(History *history);
const char *history_undo(History *history, Store *store, char *line, size_t cap);

int wallet_points(int price, int budget);
int speed_points(int prep);
void cuisine_of(Store *store, const Dish *dish, char *out, size_t cap);
int recommend_score(Store *store, const User *user, const Dish *dish);
int better_menu(const Dish *left, const Dish *right);
int better_kit(const Dish *left, const Dish *right);
void stable_dishes(Dish *items, int count, int (*better)(const Dish *, const Dish *));

typedef struct {
    Dish dish;
    int total;
} RecommendRow;

typedef struct {
    Dish dish;
    int qty;
    int line_total;
} KitPick;

typedef struct {
    KitPick picks[MAX_ITEMS];
    int count;
    int spend;
    int score_sum;
} KitPlan;

int better_recommend(const RecommendRow *left, const RecommendRow *right);
int rank_recommend(Store *store, const User *user, RecommendRow *rows);
void plan_kit(Store *store, int weeks, int budget, KitPlan *plan);

int menu_lines(Store *store, const char *rid, int max_price, int limit, char (*lines)[MAX_LINE]);
int recommend_lines(Store *store, const User *user, int k, char (*lines)[MAX_LINE]);
int kit_lines(Store *store, int weeks, int budget, char (*lines)[MAX_LINE]);

void top_restaurant(Store *store, char *out, size_t cap);
void top_dish(Store *store, char *out, size_t cap);
int stats_lines(Store *store, History *history, char (*lines)[MAX_LINE]);

#endif
