#ifndef CUISINE_APP_H
#define CUISINE_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REST 32
#define MAX_DISH 256
#define MAX_ORDER 1024
#define MAX_HIST 2048
#define MAX_LINES 5
#define MAX_CUSTOMS 3
#define MAX_TOKENS 64
#define NAME_CAP 32
#define CODE_CAP 16

#define FEE_NUM 15
#define FEE_DEN 100
#define PREP_FLOOR 5

typedef struct {
    int id;
    char name[NAME_CAP];
    int capacity;
    int prep;
} Restaurant;

typedef struct {
    int id;
    int rid;
    char name[NAME_CAP];
    int price;
    int prep;
    char diet[CODE_CAP];
} Dish;

typedef struct {
    int dish_id;
    int qty;
} Line;

typedef struct {
    int id;
    int rid;
    int slot;
    char mode[CODE_CAP];
    Line lines[MAX_LINES];
    int nlines;
    char customs[MAX_CUSTOMS][CODE_CAP];
    int ncustoms;
    char status[CODE_CAP];
} Order;

typedef struct {
    Restaurant restaurants[MAX_REST];
    int nrest;
    Dish dishes[MAX_DISH];
    int ndish;
    Order orders[MAX_ORDER];
    int norder;
} Store;

typedef struct {
    char kind[CODE_CAP];
    int target;
    int has_snapshot;
    Order snapshot;
} Frame;

typedef struct {
    Frame frames[MAX_HIST];
    int count;
} History;

typedef struct {
    int dish_id;
    int units;
    int money;
} RankRow;

extern const char *CUSTOM_NAMES[4];
extern const int CUSTOM_CENTS[4];
extern const int CUSTOM_PREP[4];
extern char g_err[CODE_CAP];

void err_reset(void);
void err_set(const char *code);
int err_active(void);

void copy_str(char *dst, const char *src, int cap);
int custom_index(const char *code);
int check_diet(const char *diet);
int check_mode(const char *mode);

int tokenize(char *line, char **tokens, int cap);
int parse_int(const char *tok, int *out);
int parse_bounded(const char *tok, int low, int high, int *out);
int parse_pair(const char *tok, int *dish_id, int *qty);
int parse_slot(const char *tok, int *out);
int parse_name(const char *tok, char *dst, int cap);
int check_enum(const char *tok, const char *const *allowed, int count);
int parse_status_filter(const char *tok, char *dst, int cap);

Restaurant *find_restaurant(Store *store, int rid);
Dish *find_dish(Store *store, int did);
Order *find_order(Store *store, int oid);
int insert_restaurant(Store *store, int rid, const char *name, int capacity, int prep);
int insert_dish(Store *store, int did, int rid, const char *name, int price, int prep,
                const char *diet);
int insert_order(Store *store, int oid, int rid, int slot, const char *mode);
void remove_restaurant(Store *store, int rid);
void remove_dish(Store *store, int did);
void remove_order(Store *store, int oid);
int slot_load(Store *store, int rid, int slot, int skip_oid);
void dish_revenue(Store *store, int rid, int *units, int *money);
void sorted_dish_ids(Store *store, int rid, int *ids, int *count);

int order_units(const Order *order);
int custom_cents(const Order *order);
int custom_prep_sum(const Order *order);
int order_subtotal(Store *store, const Order *order);
int order_fee(Store *store, const Order *order);
int order_total(Store *store, const Order *order);
int order_prep(Store *store, const Order *order);

int add_restaurant(Store *store, History *history, int rid, const char *name, int capacity,
                   int prep);
int add_dish(Store *store, History *history, int did, int rid, const char *name, int price,
             int prep, const char *diet);
int add_order(Store *store, History *history, int oid, int rid, int slot, const char *mode,
              const int *dish_ids, const int *qtys, int nlines);
int apply_custom(Store *store, History *history, int oid, const char *code);
int schedule_order(Store *store, History *history, int oid, int slot);
int cancel_order(Store *store, History *history, int oid);

void history_push(History *history, const char *kind, int target, const Order *snapshot);
int history_undo(History *history, Store *store, char *kind_out, int *target_out);

void menu_report(Store *store, int rid);
void orders_report(Store *store, int rid, const char *status);
void rank_report(Store *store, int rid, int k);
void stats_report(Store *store, int rid, int scoped);

int median_of(int *values, int count);
void peak_slot(Order **orders, int count, int *slot_out, int *count_out);

#endif
