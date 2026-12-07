#ifndef RETAIL_COMMON_H
#define RETAIL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_CASH INT64_C(1000000000)
#define MAX_CAPACITY INT64_C(100000)
#define MAX_STAFF INT64_C(100)
#define MAX_UNIT_VALUE INT64_C(100000)
#define MAX_DEMAND INT64_C(10000)
#define MAX_MARKETING INT64_C(10000)
#define MAX_PRODUCTS 64
#define MAX_SKU 17
#define MAX_LINE 256
#define MAX_OUT_LINES 56
#define MAX_ARGS 8
#define MAX_ARG_KEY 24
#define MAX_ARG_VALUE 40
#define MAX_CMD_NAME 16

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_FUNDS,
    ST_CAPACITY,
    ST_STATE,
    ST_SYNTAX,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char sku[MAX_SKU];
    int64_t qty;
    int64_t cost;
    int64_t price;
} Product;

typedef struct {
    char sku[MAX_SKU];
    int64_t units;
} SoldEntry;

typedef struct {
    bool ready;
    int64_t cash;
    int64_t capacity;
    int64_t staff;
    int64_t day;
    int64_t revenue;
    int64_t expense;
    int64_t units_sold;
    Product products[MAX_PRODUCTS];
    int product_count;
    SoldEntry sold[MAX_PRODUCTS];
    int sold_count;
} StoreState;

typedef struct {
    char key[MAX_ARG_KEY];
    char value[MAX_ARG_VALUE];
} Arg;

typedef struct {
    char name[MAX_CMD_NAME];
    Arg args[MAX_ARGS];
    int arg_count;
} ParsedCommand;

typedef struct {
    StoreState *slots;
    int count;
    int capacity;
    int cursor;
} Journal;

typedef struct {
    StoreState state;
    Journal journal;
} Engine;

typedef struct {
    char sku[MAX_SKU];
    int64_t price;
    int64_t stock;
    int64_t sold;
} SearchRow;

typedef struct {
    int64_t day;
    int64_t cash;
    int64_t stock;
    int64_t revenue;
    int64_t profit;
    int64_t margin;
    int64_t sold;
    int64_t median;
    char top[MAX_SKU];
} Report;

StatusCode lex_parse(const char *line, ParsedCommand *command);
StatusCode lex_decode_int(const ParsedCommand *command, const char *key, int64_t low, int64_t high, int64_t *value);
StatusCode lex_decode_optional_int(const ParsedCommand *command, const char *key, int64_t fallback, int64_t low, int64_t high, int64_t *value);
int lex_validate(const ParsedCommand *command, const char *const *required, int required_count, const char *const *optional, int optional_count);
StatusCode lex_decode_choice(const ParsedCommand *command, const char *key, const char *const *choices, int choice_count, const char *fallback, const char **value);

bool dom_valid_sku(const char *sku);
int64_t dom_trunc_div(int64_t numerator, int64_t denominator);
const char *dom_status_text(StatusCode code);
void dom_init_state(StoreState *state, int64_t cash, int64_t capacity, int64_t staff);

Product *reg_find(StoreState *state, const char *sku);
const Product *reg_find_const(const StoreState *state, const char *sku);
Product *reg_restock(StoreState *state, const char *sku, int64_t qty, int64_t cost, int64_t price);
int64_t reg_total_stock(const StoreState *state);
void reg_sorted(const StoreState *state, Product *out, int *count);
void reg_set_qty(StoreState *state, const char *sku, int64_t qty);
int64_t reg_sold_get(const StoreState *state, const char *sku);
void reg_sold_add(StoreState *state, const char *sku, int64_t units);

StatusCode jrn_reset(Journal *journal, const StoreState *state);
StatusCode jrn_commit(Journal *journal, const StoreState *state);
StatusCode jrn_rollback(Journal *journal, int64_t steps, StoreState *restored);
void jrn_free(Journal *journal);

StatusCode ops_init(Engine *engine, int64_t cash, int64_t capacity, int64_t staff, char *out);
StatusCode ops_stock(Engine *engine, const char *sku, int64_t qty, int64_t cost, int64_t price, char *out);
StatusCode ops_tick(Engine *engine, int64_t demand, int64_t staff, int64_t marketing, char lines[][MAX_LINE], int *line_count);
StatusCode ops_rollback(Engine *engine, int64_t steps, char *out);

int srch_scan(const StoreState *state, int64_t min_price, int64_t max_price, const char *sort_key, const char *order, int64_t limit, SearchRow *rows, int64_t *count, int *shown);
bool srch_row_before(const SearchRow *left, const SearchRow *right, const char *sort_key, const char *order);

void met_compute_report(const StoreState *state, Report *report);
void met_render_report(const StoreState *state, char *out);
void met_render_filter(const SearchRow *rows, int shown, int64_t count, char lines[][MAX_LINE], int *line_count);

#endif
