#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRICE 100000LL
#define MAX_COST 100000LL
#define MAX_QTY 5000LL
#define MAX_DAYS 30LL
#define MAX_WAGE 5000LL
#define MAX_STAFF 6
#define MAX_CASH 100000000LL
#define MAX_CAPACITY 10000LL
#define MAX_RANK 20LL
#define MAX_DEPTH 100
#define MAX_SKUS 1024
#define MAX_TOKEN 128
#define MAX_ARGS 8

typedef struct {
    char id[17];
    long long qty;
    long long cost;
    long long price;
    long long sold;
    long long revenue;
    long long cogs;
    long long stockouts;
} Sku;

typedef struct {
    char id[17];
    long long wage;
} Staff;

typedef struct {
    bool ready;
    long long day;
    long long cash;
    long long capacity;
    long long reputation;
    long long units_sold;
    long long revenue;
    long long cogs;
    long long wages;
    long long lost;
    long long stockouts;
    Sku skus[MAX_SKUS];
    int sku_count;
    Staff staff[MAX_STAFF];
    int staff_len;
} GameState;

typedef struct {
    bool ready;
    long long day;
    long long cash;
    long long capacity;
    long long reputation;
    long long units_sold;
    long long revenue;
    long long cogs;
    long long wages;
    long long lost;
    long long stockouts;
    Sku skus[MAX_SKUS];
    int sku_count;
    Staff staff[MAX_STAFF];
    int staff_len;
} Snapshot;

typedef struct {
    Snapshot *items[MAX_DEPTH];
    int count;
} History;

int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool parse_int(const char *tok, long long *out);
bool in_range(long long value, long long low, long long high);
bool valid_id(const char *tok);
void upper_copy(const char *src, char *dst, int cap);

void state_init(GameState *state);
void state_reset(GameState *state, long long cash, long long capacity);
Sku *find_sku(GameState *state, const char *sku_id);
Sku *create_sku(GameState *state, const char *sku_id);
long long used_capacity(const GameState *state);
int staff_count(const GameState *state);
long long total_wages(const GameState *state);
void snapshot_state(const GameState *state, Snapshot *out);
void restore_state(GameState *state, const Snapshot *snap);

const char *apply_stock(GameState *state, const char *sku_id, long long qty, long long unit_cost);
const char *apply_price(GameState *state, const char *sku_id, long long price);
const char *apply_staff(GameState *state, const char *emp_id, long long wage);

void history_init(History *hist);
void history_clear(History *hist);
void history_push(History *hist, const Snapshot *snap);
bool history_undo(History *hist, GameState *state);

void print_sku(const Sku *sku);
void print_state(const GameState *state);
void print_sku_list(const GameState *state);
bool print_query(const GameState *state, const char *sku_id);

void print_rank(const GameState *state, long long k);

long long demand_for(const GameState *state, const Sku *sku, long long reputation);
const char *advance_game(GameState *state, long long days);
void print_stats(const GameState *state);

#endif
