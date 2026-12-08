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

#define MAX_STORES 64
#define MAX_SKUS 32
#define MAX_STOCK 100000
#define MAX_ARGS 4
#define MAX_LINES 80
#define MAX_JOURNAL 1024
#define LINE_CAP 192

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX,
    ST_EXISTS, ST_CAPACITY, ST_FUNDS, ST_RANGE, ST_SKU,
    ST_ID, ST_REGION, ST_PRICE, ST_STATE
} StatusCode;

typedef struct {
    char name[12];
    int64_t qty;
    int64_t avg_cost;
    int64_t price;
} Sku;

typedef struct {
    char sid[16];
    char region[16];
    int64_t initial_cash;
    int64_t cash;
    int64_t revenue;
    int64_t units;
    int64_t days;
    int64_t lift_bps;
    int64_t lift_days;
    int item_count;
    Sku items[MAX_SKUS];
} Store;

typedef struct {
    Store stores[MAX_STORES];
    int count;
} Registry;

typedef struct {
    char cmd[16];
    int argc;
    char args[MAX_ARGS][32];
} Parsed;

typedef struct {
    bool ok;
    StatusCode code;
    char line[LINE_CAP];
} Result;

typedef struct {
    char cmd[16];
    int argc;
    char args[MAX_ARGS][32];
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    int64_t count;
    int64_t net;
    int64_t revenue;
    int64_t units;
    int64_t stock;
} Totals;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t top;
    int64_t outliers;
} Stats;

typedef struct {
    char text[LINE_CAP];
} TextLine;

typedef struct {
    int count;
    TextLine items[MAX_LINES];
} Lines;

void lex_upper(char *text);
StatusCode lex_parse_line(const char *line, Parsed *out);
bool lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_valid_id(const char *text);
bool lex_valid_sku(const char *text);

void dom_make_store(Store *store, const char *sid, const char *region, int64_t cash);
Sku *dom_find_sku(Store *store, const char *name);
void dom_add_stock(Store *store, const char *name, int64_t qty, int64_t unit_cost);
int64_t dom_inventory_value(const Store *store);
int64_t dom_stock_units(const Store *store);
int64_t dom_net_profit(const Store *store);
int64_t dom_demand_for(const Sku *item);
void dom_sell_day(Store *store, int64_t *revenue, int64_t *units);

Store *reg_find(Registry *reg, const char *sid);
StatusCode reg_add(Registry *reg, const Store *store);
bool reg_remove(Registry *reg, const char *sid);
void reg_reset(Registry *reg);
int reg_count(const Registry *reg);
int reg_ordered(Registry *reg, Store **out, int cap);
Totals reg_totals(const Registry *reg);

void jrn_append(Journal *journal, const Parsed *parsed);
int jrn_size(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int count);
void jrn_clear(Journal *journal);

Result ops_apply(Registry *reg, const Parsed *parsed, Journal *journal, bool record);
bool ops_rebuild(Registry *reg, const JournalEntry *entries, int count);

int srch_inventory_lines(const Store *store, Lines *out);
int srch_region_report(Registry *reg, const char *region, Lines *out);
int srch_rank_report(Registry *reg, int limit, Lines *out);
int srch_all_report(Registry *reg, Lines *out);

void met_store_line(const Store *store, char *out, size_t cap);
void met_total_line(const Registry *reg, char *out, size_t cap);
Stats met_calculate_stats(Registry *reg);
void met_stats_line(Registry *reg, char *out, size_t cap);

void lines_add(Lines *lines, const char *text);
const char *st_code(StatusCode code);
#endif
