#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_MAX 64
#define MAX_TOKENS 12
#define MAX_PRODUCTS 50
#define MAX_HISTORY 1000

#define MAX_CASH 1000000000000LL
#define MAX_PRICE 1000000000LL
#define MAX_STOCK 10000LL
#define MAX_DAYS 365LL

typedef struct {
    char id[33];
    char name[33];
    char category[33];
    long long cost;
    long long price;
    long long stock;
    long long promo;
    long long sold;
    long long revenue;
} Product;

typedef struct {
    long long cash;
    long long fees;
    int capacity;
    long long fee;
    int count;
    Product products[MAX_PRODUCTS];
} Snapshot;

typedef struct {
    bool ready;
    long long cash;
    long long fees;
    int capacity;
    long long fee;
    int count;
    Product products[MAX_PRODUCTS];
} Store;

typedef struct {
    int count;
    Snapshot snaps[MAX_HISTORY];
} History;

typedef struct {
    long long sold;
    long long revenue;
    long long fees;
} AdvanceSummary;

typedef struct {
    Product product;
    long long profit;
} RankedProduct;

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool is_word(const char *text);
int parse_integer(const char *token, long long low, long long high,
                  long long *out);
const char *integer_error(int status);

void empty_store(Store *store);
void create_store(Store *store, long long cash, int capacity, long long fee);
long long effective_price(const Product *product);
long long product_profit(const Product *product);
int find_product(const Store *store, const char *product_id);
void copy_word(char *dest, size_t capacity, const char *source);
void make_snapshot(const Store *store, Snapshot *snap);
void restore_snapshot(Store *store, const Snapshot *snap);

void trim_history(History *history);
void record_snapshot(Store *store, History *history);
int history_depth(const History *history);
const char *undo_last(Store *store, History *history, int count);

const char *add_product(Store *store, History *history, const char *product_id,
                        const char *name, const char *category, long long cost,
                        long long price, long long stock);
const char *update_product(Store *store, History *history,
                           const char *product_id, long long price,
                           long long stock, long long promo);
const char *delete_product(Store *store, History *history,
                           const char *product_id);
void advance_days(Store *store, History *history, int days,
                  AdvanceSummary *summary);

int top_products(const Store *store, int limit, const char *category,
                 RankedProduct *out, int capacity);
void build_stats(const Store *store, char *out, size_t capacity);
const char *run_query(const Store *store, char tokens[][TOKEN_MAX], int count);

#endif
