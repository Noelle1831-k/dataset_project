#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SKUS 128
#define MAX_HISTORY 64
#define SKU_LEN 16
#define MAX_TOKENS 8
#define TOKEN_LEN 32
#define OUT_SIZE 16384
#define MAX_ABS 1000000000LL

typedef struct {
    char name[SKU_LEN];
    long long on_hand;
    long long avg_cost;
    long long sold;
    long long revenue;
    long long stockouts;
    long long demand;
} Sku;

typedef struct {
    long long cash;
    long long capacity;
    long long tick;
    long long holding;
    long long cogs;
    int sku_count;
    Sku skus[MAX_SKUS];
} Snapshot;

typedef struct {
    int ready;
    long long cash;
    long long capacity;
    long long tick;
    long long holding;
    long long cogs;
    int sku_count;
    Sku skus[MAX_SKUS];
    int hist_count;
    Snapshot history[MAX_HISTORY];
} State;

extern const char *const ERR_ARGS;
extern const char *const ERR_RANGE;
extern const char *const ERR_SKU;
extern const char *const ERR_STATE;
extern const char *const ERR_CASH;
extern const char *const ERR_CAPACITY;
extern const char *const ERR_NOENT;
extern const char *const ERR_UNDO;
extern const char *const ERR_CMD;

int tokenize(const char *line, char tokens[][TOKEN_LEN]);
bool parse_int(const char *text, long long *value);
bool int_arg(const char tokens[][TOKEN_LEN], int count, int index, long long *value);
bool valid_sku(const char *text);

void state_init(State *state);
Sku *find_sku(State *state, const char *name);
Sku *ensure_sku(State *state, const char *name);
long long total_onhand(const State *state);
int sku_count(const State *state);
void accrue_holding(State *state);

void capture(const State *state, Snapshot *snap);
void push_history(State *state);
void restore(State *state, const Snapshot *snap);
void cmd_undo(State *state, const char tokens[][TOKEN_LEN], int count, char *out);

void cmd_buy(State *state, const char tokens[][TOKEN_LEN], int count, char *out);
void cmd_sell(State *state, const char tokens[][TOKEN_LEN], int count, char *out);

void cmd_query(State *state, const char tokens[][TOKEN_LEN], int count, char *out);

int collect_rows(const State *state, const Sku *rows[]);
void cmd_rank(State *state, const char tokens[][TOKEN_LEN], int count, char *out);

long long median_cost(const State *state);
long long total_of(const State *state, int field);
void cmd_stats(State *state, const char tokens[][TOKEN_LEN], int count, char *out);

void do_init(State *state, const char tokens[][TOKEN_LEN], int count, char *out);
void dispatch(State *state, const char tokens[][TOKEN_LEN], int count, char *out);
int run(FILE *input);

#endif
