#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

#define MAX_MONEY 1000000000LL
#define MAX_PRICE 10000000LL
#define MAX_UNITS 1000000
#define MAX_PRODUCTS 128
#define MAX_NAME_LEN 24
#define MAX_CATEGORY_LEN 16
#define HISTORY_LIMIT 200

typedef struct {
    int sku;
    char name[MAX_NAME_LEN + 1];
    long long price;
    long long cost;
    int stock;
    int sold;
    long long revenue;
    char category[MAX_CATEGORY_LEN + 1];
} Product;

typedef struct {
    long long cash;
    int capacity;
    int turn;
    int awareness;
    Product products[MAX_PRODUCTS];
    int product_count;
    long long overhead_paid;
    long long marketing_spent;
} Store;

typedef struct {
    Store *frames;
    int count;
    int limit;
} History;

int category_factor(const char *category);
int is_known_category(const char *category);
void store_init(Store *store, long long cash, int capacity);
void product_init(Product *product, int sku, const char *name, long long price,
                  long long cost, int stock, const char *category);
int total_stock(const Store *store);
int free_capacity(const Store *store);
Product *find_product(Store *store, int sku);
const Product *find_product_const(const Store *store, int sku);

int history_init(History *history, int limit);
void history_free(History *history);
void push_snapshot(History *history, const Store *store);
int rollback(History *history, Store *store);
void clear_history(History *history);

int split_words(char *scratch, char *words[], int max_words);
void upper_copy(const char *source, char *target, size_t size);
void lower_copy(const char *source, char *target, size_t size);
int is_known_command(const char *verb);
int parse_integer(const char *token, long long low, long long high,
                  const char *code, long long *value, const char **err);
int parse_word(const char *token, size_t max_len, char *target, size_t size,
               const char **err);
int expect_args(int count, int expected, const char **err);
void emit_line(char *buf, size_t size, size_t *used, const char *fmt, ...);

int apply_add(Store *store, int sku, const char *name, long long price,
              long long cost, int stock, const char *category, char *buf,
              size_t size, size_t *used, const char **err);
int apply_price(Store *store, int sku, long long price, char *buf, size_t size,
                size_t *used, const char **err);
int apply_buy(Store *store, int sku, int qty, char *buf, size_t size,
              size_t *used, const char **err);
int apply_market(Store *store, long long budget, char *buf, size_t size,
                 size_t *used, const char **err);
int apply_step(Store *store, char *buf, size_t size, size_t *used,
               const char **err);
int demand_for(const Product *product, int awareness);

int list_products(const Store *store, const Product **out, int max);
int list_category(const Store *store, const char *category, const Product **out,
                  int max);
long long total_units(const Product **products, int count);
int count_in_stock(const Product **products, int count);
long long inventory_value(const Product **products, int count);
long long cogs_for(const Product **products, int count);
long long average_price(const Product **products, int count);
int best_sku(const Product **products, int count);

void rank_products(const Product **products, int count, int limit, char *buf,
                   size_t size, size_t *used);
const Product *leader(const Product **products, int count);

void stats_lines(const Store *store, const Product **products, int count,
                 char *buf, size_t size, size_t *used);

#endif
