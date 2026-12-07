#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DISHES 64
#define MAX_STAFF 16
#define MAX_HISTORY 64
#define MAX_NAME 16
#define UNIT_COST 180
#define BASE_CAPACITY 500
#define INT_LIMIT 2147483647
#define OUT_CAP 8192

typedef struct {
    char name[MAX_NAME + 1];
    int price;
    int units;
    int prep_ms;
    int plates;
    int revenue;
    int cost;
} Dish;

typedef struct {
    int id;
    int skill;
    int wage;
} Staff;

typedef struct {
    int cash;
    int stock;
    int tick;
    int revenue;
    int plates;
    int cost;
    int dish_count;
    int staff_count;
    Dish dishes[MAX_DISHES];
    Staff staff[MAX_STAFF];
} State;

typedef struct {
    State snaps[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char name[MAX_NAME + 1];
    int net;
    int plates;
} Entry;

typedef struct {
    bool found;
    char name[MAX_NAME + 1];
    int net;
} BestDish;

int tokenize(char *line, char **tokens, int max_tokens);
bool parse_int(const char *tok, int *out);
bool parse_name(const char *tok, char *out);
void buf_printf(char *buf, size_t cap, const char *fmt, ...);

void init_state(State *state, int cash, int stock);
Dish *find_dish(State *state, const char *name);
Staff *find_staff(State *state, int id);
int total_capacity(const State *state);
int total_wages(const State *state);
void snapshot(const State *state, State *out);
void restore(State *state, const State *snapshot_state);

bool handle_init(State *state, History *hist, char **args, int argc, char *out);
void cmd_buy(State *state, char **args, int argc, char *out);
void cmd_dish(State *state, char **args, int argc, char *out);
void cmd_staff(State *state, char **args, int argc, char *out);
void cmd_serve(State *state, char **args, int argc, char *out);
void cmd_drop(State *state, char **args, int argc, char *out);
void cmd_step(State *state, char *out);

void record_state(State *state, History *hist);
void drop_state(History *hist);
int history_depth(const History *hist);
void undo_steps(State *state, History *hist, int steps, char *out);

int collect_entries(const State *state, Entry *entries, int max_entries);
int collect_prices(const State *state, int *prices, int max_prices);
BestDish best_by_net(const State *state);
int count_active_staff(const State *state);

void cmd_rank(const State *state, char **args, int argc, char *out);
void cmd_stats(const State *state, int undo_depth, char *out);

#endif
