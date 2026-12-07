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

#define CAPITAL_MAX INT64_C(1000000000000000)
#define PRICE_MAX INT64_C(1000000)
#define STOCK_MAX INT64_C(100000)
#define REPUTATION_MAX INT64_C(10000)
#define MAX_PRODUCTS 200
#define MAX_FIELDS 8
#define SKU_MAX 12
#define VALUE_MAX 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_CAPITAL,
    ST_STATE,
    ST_HISTORY,
    ST_RANGE,
    ST_LIMIT
} StatusCode;

typedef struct {
    char sku[SKU_MAX + 1];
    int64_t price;
    int64_t cost;
    int64_t stock;
    int64_t sold;
    int64_t revenue;
    int64_t margin;
} Product;

typedef struct {
    int64_t capital;
    int64_t reputation;
    int64_t tick;
    bool initialized;
    Product products[MAX_PRODUCTS];
    int count;
} StoreState;

typedef struct {
    char key[16];
    char value[VALUE_MAX];
} Field;

typedef struct {
    char verb[16];
    Field fields[MAX_FIELDS];
    int nfields;
    bool stop;
} Command;

typedef struct {
    StoreState *state;
} Registry;

typedef struct {
    StoreState *states;
    int len;
    int cap;
    int64_t events;
} Journal;

typedef struct {
    StoreState state;
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    int64_t ticks;
    int64_t sold;
    int64_t revenue;
    int64_t margin;
    int64_t stockouts;
} StepResult;

typedef struct {
    int64_t tick;
    int64_t products;
    int64_t capital;
    int64_t inventory;
    int64_t equity;
    int64_t reputation;
    int64_t history;
} Summary;

typedef struct {
    int64_t min_price;
    int64_t max_price;
    int64_t min_stock;
    int64_t max_stock;
    char sort[16];
    int64_t limit;
} FilterCriteria;

typedef struct {
    int64_t avg_price;
    int64_t median_price;
    int64_t avg_stock;
    int64_t margin_bps;
    int64_t revenue;
    int64_t margin;
    int64_t sold;
} Kpis;

const char *st_code(StatusCode status);
int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_trunc_div(int64_t value, int64_t divisor);
void dom_state_init(StoreState *state);
void dom_clone_state(const StoreState *source, StoreState *target);
int64_t dom_inventory(const StoreState *state);
int64_t dom_equity(const StoreState *state);
void dom_build_product(Product *item, const char *sku, int64_t price,
                       int64_t cost, int64_t stock);
StatusCode dom_validate_bounds(int64_t price, int64_t cost, int64_t stock);

const char *lex_parse_line(const char *line, Command *command);
const char *lex_nonnegative(const char *text, int64_t *value);
const char *lex_sku(const char *text, char output[SKU_MAX + 1]);
const char *lex_require_keys(const Command *command, const char *const keys[],
                             int count);
const char *lex_allow_only(const Command *command, const char *const keys[],
                           int count);
const char *lex_get(const Command *command, const char *key);
bool lex_has(const Command *command, const char *key);

void reg_attach(Registry *registry, StoreState *state);
int reg_count(const Registry *registry);
Product *reg_get(Registry *registry, const char *sku, StatusCode *status);
Product *reg_add(Registry *registry, const char *sku, int64_t price,
                 int64_t cost, int64_t stock, StatusCode *status);
int reg_sorted(Registry *registry, Product *items[], int capacity);
int64_t reg_inventory(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_reset(Journal *journal, const StoreState *state);
StatusCode jrn_record(Journal *journal, const StoreState *state);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps, StoreState *restored);
void jrn_free(Journal *journal);

void ops_init(Engine *engine);
void ops_destroy(Engine *engine);
StatusCode ops_require_active(const Engine *engine);
StatusCode ops_initialize(Engine *engine, int64_t capital, int64_t reputation,
                          StoreState **out);
StatusCode ops_open(Engine *engine, const char *sku, int64_t price, int64_t cost,
                    int64_t stock, Product **out);
StatusCode ops_update(Engine *engine, const char *sku, int64_t price,
                      bool set_price, int64_t stock, bool set_stock,
                      Product **out);
StatusCode ops_step(Engine *engine, int64_t ticks, StepResult *result);
StatusCode ops_rollback(Engine *engine, int64_t steps, StoreState **out);
void ops_summary(const Engine *engine, Summary *summary);

StatusCode srch_parse_filter(const Command *command, FilterCriteria *criteria);
int srch_filter(StoreState *state, const FilterCriteria *criteria, Product *rows[],
                int capacity, int *matched);
int srch_top(StoreState *state, int64_t count, Product *rows[], int capacity);

void met_kpis(const StoreState *state, Kpis *kpis);
void met_print_filter(int matched, Product *const rows[], int count);
void met_print_report(const Summary *summary, const Kpis *kpis,
                      Product *const top[], int count);

#endif
