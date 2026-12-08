#ifndef FARM_COMMON_H
#define FARM_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define MAX_PLOTS 6
#define MAX_PENS 6
#define MAX_TOKENS 12
#define MAX_KEY 24
#define MAX_RAW 24
#define MAX_NAME 16
#define MAX_ITEMS 16
#define MAX_LINE 512
#define MAX_OUT_LINES 10
#define MAX_OUT_WIDTH 480
#define FEED_UNIT_COST 5
#define MAX_DEPTH 96

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char code[32];
} Fault;

typedef struct {
    int count;
    char text[MAX_TOKENS + 1][MAX_KEY + MAX_RAW + 4];
} TokenList;

typedef struct {
    int count;
    char key[MAX_TOKENS][MAX_KEY + 1];
    char value[MAX_TOKENS][MAX_RAW + 1];
} PairList;

typedef struct {
    int count;
    char line[MAX_OUT_LINES][MAX_OUT_WIDTH];
} OutLines;

typedef struct {
    int count;
    const char *names[MAX_PLOTS];
} NameList;

typedef struct {
    int id;
    char crop[MAX_NAME];
    int64_t progress;
} Plot;

typedef struct {
    int id;
    char animal[MAX_NAME];
    int64_t feed;
    int64_t produced;
    int64_t starved;
} Pen;

typedef struct {
    char item[MAX_NAME];
    int64_t qty;
} Item;

typedef struct {
    int64_t tick;
    int64_t cash;
    int plot_count;
    int pen_count;
    Plot plots[MAX_PLOTS];
    Pen pens[MAX_PENS];
    Item items[MAX_ITEMS];
    int item_count;
} Registry;

typedef struct {
    int64_t tick;
    int64_t cash;
    int plot_count;
    int pen_count;
    Plot plots[MAX_PLOTS];
    Pen pens[MAX_PENS];
    Item items[MAX_ITEMS];
    int item_count;
} Snapshot;

typedef struct {
    Snapshot slots[MAX_DEPTH];
    int depth;
} Journal;

typedef struct {
    Registry *reg;
    Journal *log;
    bool active;
} Engine;

typedef struct {
    const char *name;
    int64_t cost;
    int64_t need;
    int64_t base;
    int64_t harvest;
} CropSpec;

typedef struct {
    const char *name;
    int64_t cost;
    int64_t consume;
    int64_t base;
    int64_t yield;
    const char *product;
} AnimalSpec;

bool fault_set(Fault *fault, const char *code);
void out_add(OutLines *out, const char *text);
void out_addf(OutLines *out, const char *format, ...);

int lex_split(const char *line, char *command, TokenList *tokens, Fault *fault);
bool lex_pairs(const TokenList *tokens, PairList *pairs, Fault *fault);
const char *lex_find(const PairList *pairs, const char *key);
bool lex_int(const PairList *pairs, const char *key, int64_t low, int64_t high,
             int64_t *out, Fault *fault);
bool lex_optional(const PairList *pairs, const char *key, int64_t fallback,
                  int64_t low, int64_t high, int64_t *out, Fault *fault);
bool lex_word(const PairList *pairs, const char *key, const NameList *allowed,
              const char *unknown_code, char *out, Fault *fault);

const CropSpec *dom_crop(const char *name);
const AnimalSpec *dom_animal(const char *name);
const NameList *dom_crop_names(void);
const NameList *dom_animal_names(void);
bool dom_is_item(const char *item);
int64_t dom_item_base(const char *item);
const char *dom_season(int64_t tick);
int64_t dom_season_bps(int64_t tick);
const char *dom_weather(int64_t tick);
int64_t dom_weather_bps(int64_t tick);
int64_t dom_weather_step(int64_t tick);
int64_t dom_price(const char *item, int64_t tick);

void reg_reset(Registry *reg, int64_t cash, int plots, int pens);
StatusCode reg_plot(Registry *reg, int id, Plot **out);
StatusCode reg_pen(Registry *reg, int id, Pen **out);
void reg_add(Registry *reg, const char *item, int64_t qty);
bool reg_take(Registry *reg, const char *item, int64_t qty);
int64_t reg_stock(const Registry *reg, const char *item);
int reg_planted(const Registry *reg);
int reg_stocked(const Registry *reg);
int64_t reg_produced_total(const Registry *reg);
int64_t reg_starved_total(const Registry *reg);
int64_t reg_inventory_value(const Registry *reg);
Snapshot reg_snapshot(const Registry *reg);
void reg_restore(Registry *reg, const Snapshot *snap);

void jrn_reset(Journal *log, const Registry *reg);
int jrn_push(Journal *log, const Registry *reg);
int jrn_depth(const Journal *log);
int jrn_rollback(Journal *log, Registry *reg, int64_t steps);

bool ops_init(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault);
bool ops_plant(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault);
bool ops_raise(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault);
bool ops_tend(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault);
bool ops_advance(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault);
bool ops_sell(Engine *eng, const PairList *pairs, OutLines *out, Fault *fault);

bool srch_filter(Registry *reg, const PairList *pairs, OutLines *out, Fault *fault);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
void met_top(const Registry *reg, char *out, size_t out_size);
bool met_report(Registry *reg, OutLines *out, Fault *fault);

bool route(Engine *eng, const char *command, const PairList *pairs, OutLines *out, Fault *fault);
int run_session(FILE *in, FILE *out_stream);

#endif
