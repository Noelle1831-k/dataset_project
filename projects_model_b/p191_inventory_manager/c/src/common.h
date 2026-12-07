#ifndef INVENTORY_COMMON_H
#define INVENTORY_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MONEY INT64_C(1000000000)
#define MAX_UNITS INT64_C(1000000)
#define SKU_MAX 32
#define MAX_FIELDS 8
#define MAX_KEY 16
#define MAX_VALUE 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_NUMBER,
    ST_RANGE,
    ST_DUP,
    ST_CAPACITY,
    ST_FUNDS,
    ST_ROLLBACK,
    ST_STATE,
    ST_COMMAND
} StatusCode;

typedef struct {
    char command[20];
    int field_count;
    char keys[MAX_FIELDS][MAX_KEY];
    char values[MAX_FIELDS][MAX_VALUE];
} LexRequest;

typedef struct {
    char sku[SKU_MAX + 1];
    int64_t price;
    int64_t unit_cost;
    int64_t reorder;
    int64_t stock;
    int64_t received;
    int64_t sold;
    int64_t stockouts;
} DomItem;

typedef struct {
    DomItem *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    int64_t capacity;
    int64_t budget;
    int64_t cash;
    int64_t revenue;
    int64_t cogs;
    int64_t demand;
    int64_t filled;
    int64_t stockouts;
    bool initialized;
} EngineState;

typedef struct {
    char sku[SKU_MAX + 1];
    bool existed;
    DomItem item;
    int64_t cash;
    int64_t revenue;
    int64_t cogs;
    int64_t demand;
    int64_t filled;
    int64_t stockouts;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    DomItem *items;
    size_t count;
} ItemList;

typedef struct {
    int64_t score;
    const DomItem *item;
} RankRow;

typedef struct {
    RankRow *rows;
    size_t count;
} RankList;

typedef struct {
    int64_t skus;
    int64_t units;
    int64_t value;
    int64_t cash;
    int64_t revenue;
    int64_t cogs;
    int64_t profit;
    int64_t demand;
    int64_t filled;
    int64_t stockouts;
    int64_t fill_bps;
    int64_t turnover_bps;
    int64_t avg_stock;
    int64_t median_stock;
    int64_t p90_stock;
    int64_t low;
    int64_t out;
} Summary;

typedef struct {
    int64_t filled;
    int64_t shortfall;
    int64_t earned;
} SellOutcome;

typedef struct Engine Engine;
struct Engine {
    Registry registry;
    Journal journal;
    EngineState state;
};

StatusCode lex_parse_line(const char *line, LexRequest *request);
const char *lex_get(const LexRequest *request, const char *key);
bool lex_has(const LexRequest *request, const char *key);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value);
StatusCode lex_validate(const LexRequest *request, const char *allowed[],
                        size_t allowed_count, const char *required[],
                        size_t required_count);
const char *lex_status_code(StatusCode status);

bool dom_validate_sku(const char *sku);
StatusCode dom_build_item(const char *sku, int64_t price, int64_t cost,
                          int64_t reorder, DomItem *item);
int64_t dom_value(const DomItem *item);
const char *dom_stock_status(const DomItem *item);
int64_t dom_weighted_cost(int64_t stock, int64_t old_cost, int64_t qty,
                          int64_t incoming_cost);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
void reg_clear(Registry *registry);
StatusCode reg_add(Registry *registry, const DomItem *item);
DomItem *reg_find(Registry *registry, const char *sku);
StatusCode reg_get(Registry *registry, const char *sku, DomItem **item);
StatusCode reg_put(Registry *registry, const DomItem *item);
void reg_remove(Registry *registry, const char *sku);
size_t reg_count(const Registry *registry);
int64_t reg_total_units(const Registry *registry);
int64_t reg_total_value(const Registry *registry);
int64_t reg_low_count(const Registry *registry);
int64_t reg_out_count(const Registry *registry);
const DomItem *reg_at(const Registry *registry, size_t index);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_clear(Journal *journal);
size_t jrn_size(const Journal *journal);
StatusCode jrn_record(Journal *journal, const EngineState *state,
                      const DomItem *before, const char *sku);
StatusCode jrn_rollback(Journal *journal, Engine *engine, int64_t steps);

void eng_init(Engine *engine);
void eng_free(Engine *engine);
void eng_reset(Engine *engine, int64_t capacity, int64_t budget);
StatusCode eng_add(Engine *engine, const char *sku, int64_t price, int64_t cost,
                   int64_t reorder);
StatusCode eng_receive(Engine *engine, const char *sku, int64_t qty,
                       bool has_cost, int64_t unit_cost);
StatusCode eng_sell(Engine *engine, const char *sku, int64_t qty, bool has_price,
                    int64_t price, SellOutcome *outcome);
StatusCode eng_rollback(Engine *engine, int64_t steps, size_t *remaining);
StatusCode eng_require_active(const Engine *engine);

StatusCode srch_filter(const Registry *registry, int64_t min_stock,
                       int64_t max_stock, const char *sort_key, size_t top,
                       ItemList *list);
StatusCode srch_leaderboard(const Registry *registry, size_t top, RankList *list);
void srch_free_items(ItemList *list);
void srch_free_ranks(RankList *list);

int64_t met_service_score(const DomItem *item);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int pct);
StatusCode met_evaluate(const Registry *registry, const EngineState *state,
                        Summary *summary);
void met_report_line(const Summary *summary, char *buffer, size_t size);

#endif
