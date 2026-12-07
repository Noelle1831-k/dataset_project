#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOK_MAX 34
#define TOK_COUNT 24
#define ID_MAX 33
#define STORE_CAP 4096
#define HISTORY_CAP 5000
#define MAX_INT 99999999LL

typedef struct {
    char oid[ID_MAX];
    char product[ID_MAX];
    char retailer[ID_MAX];
    long long base;
    long long ship;
    long long coupon;
    long long stock;
    long long rating;
} Offer;

typedef struct {
    Offer *items;
    int count;
    int capacity;
} Store;

typedef struct {
    int kind; /* 0 none, 1 add, 2 update, 3 delete */
    char id[ID_MAX];
    bool has_before;
    Offer before;
} Record;

typedef struct {
    Record *frames;
    int count;
    int capacity;
} History;

typedef struct {
    bool ok;
    char product[ID_MAX];
    bool has_max;
    long long max_total;
    bool has_min;
    long long min_rating;
    bool has_retailer;
    char retailer[ID_MAX];
} Filters;

typedef struct {
    Store store;
    History history;
} Engine;

long long offer_total(const Offer *offer);
long long offer_discounted(const Offer *offer);
bool offer_buyable(const Offer *offer);

int tokenize_line(const char *line, char tokens[TOK_COUNT][TOK_MAX]);
bool is_ident(const char *text);
bool parse_int(const char *text, long long *out);
bool parse_range(const char *text, long long low, long long high, long long *out);

void store_init(Store *store);
void store_free(Store *store);
int store_size(const Store *store);
bool store_full(const Store *store);
Offer *store_get(Store *store, const char *oid);
const Offer *store_find(const Store *store, const char *oid);
bool store_put(Store *store, const Offer *offer);
bool store_remove(Store *store, const char *oid, Offer *out);
bool store_any_product(const Store *store, const char *product);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const Record *rec);
int history_undo(History *history, Store *store, int count);
int history_depth(const History *history);

int create_offer(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
                 Record *rec, const char **err);
int set_field(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
              Record *rec, const char **err);
int replace_fields(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
                   Record *rec, const char **err);
int delete_offer(Store *store, char tokens[TOK_COUNT][TOK_MAX], int n,
                 Record *rec, const char **err);

bool parse_filters(char tokens[TOK_COUNT][TOK_MAX], int n, Filters *out);
bool offer_matches(const Offer *offer, const Filters *filters);
int collect_offers(const Store *store, const Filters *filters, Offer *out, int max);
void format_offer(const Offer *offer, char *buf, size_t len);

bool compare_offer_rows(const Offer *a, const Offer *b);
void sort_offers(Offer *rows, int n);
int top_k(Offer *rows, int n, long long k);
void format_ranked(int pos, const Offer *offer, char *buf, size_t len);

long long integer_mean(const long long *values, int n);
long long integer_median(const long long *values, int n);
long long mean_abs_deviation(const long long *values, int n, long long mean);
long long outlier_count(const long long *values, int n);
void top_retailer(const Store *store, const char *product, char *buf, size_t len);
void print_report(const Store *store, const char *product);
long long savings(long long base_total, long long best_total);

int dispatch_line(Engine *engine, const char *line);

#endif
