#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MONEY 1000000000LL
#define MAX_ID_LEN 24
#define MAX_NAME_LEN 32
#define MAX_CATEGORY_LEN 16
#define MAX_TOKENS 16

typedef struct {
    char pid[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    long long revenue;
    long long cost;
    char category[MAX_CATEGORY_LEN + 1];
} Product;

typedef struct {
    Product *items;
    size_t count;
    size_t capacity;
} Store;

typedef struct {
    char operation[8];
    Product snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    size_t count;
    size_t capacity;
    size_t limit;
} History;

typedef struct {
    int argc;
    char *argv[MAX_TOKENS];
} ParsedCommand;

typedef struct {
    size_t count;
    long long revenue;
    long long cost;
    long long profit;
    long long margin;
    long long avg_revenue;
    long long avg_cost;
    long long avg_profit;
    char best[MAX_ID_LEN + 1];
    char worst[MAX_ID_LEN + 1];
} AggregateStats;

ParsedCommand parse_command(char *line);
bool parse_signed_int(const char *text, long long *value);
bool parse_money(const char *text, long long minimum, long long *value);
bool parse_positive_int(const char *text, long long *value);
bool valid_id(const char *text);
bool valid_category(const char *text);
bool valid_name(const char *text);

long long trunc_div(long long numerator, long long denominator);
long long margin_bp(long long revenue, long long cost);

bool store_init(Store *store);
void store_free(Store *store);
bool store_add(Store *store, const Product *product);
Product *store_find(Store *store, const char *pid);
bool store_remove(Store *store, const char *pid, Product *removed);
void store_replace(Store *store, const Product *product);

bool history_init(History *history, size_t limit);
void history_free(History *history);
void history_record(History *history, const char *operation, const Product *snapshot);
bool history_undo(History *history, Store *store, char *operation, size_t operation_size,
                  char *pid, size_t pid_size);
void perform_undo(Store *store, History *history, FILE *out);

void add_product(Store *store, History *history, char **args, int argc, FILE *out);
void update_product(Store *store, History *history, char **args, int argc, FILE *out);
void delete_product(Store *store, History *history, char **args, int argc, FILE *out);

Product *collect_products(const Store *store, const char *category, size_t *out_count);
void list_products(const Store *store, const char *category, FILE *out);
Product *order_products(const Store *store, const char *category, size_t *out_count);
void rank_lines(const Store *store, const char *category, long long limit, FILE *out);
AggregateStats aggregate(const Store *store, const char *category);
void report_lines(const Store *store, const char *category, FILE *out);

void dispatch_line(Store *store, History *history, const char *line, FILE *out);
int run_cli(FILE *input, FILE *output);

#endif
