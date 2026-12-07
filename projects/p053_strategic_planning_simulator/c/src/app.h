#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 4096
#define MAX_TOKENS 8
#define ID_CAP 17
#define WORD_CAP 9
#define HISTORY_CAP 64

typedef struct {
    char uid[ID_CAP];
    char name[ID_CAP];
    char kind[WORD_CAP];
    char status[WORD_CAP];
    long long power;
    long long cost;
} Unit;

typedef struct {
    long long tick;
    long long budget;
    int count;
    Unit *units;
} Snapshot;

typedef struct {
    long long tick;
    long long budget;
    int count;
    Unit units[MAX_UNITS];
} Store;

typedef struct {
    Snapshot stack[HISTORY_CAP];
    int size;
} History;

int split_ws(char *line, char **tokens, int max);
int is_alpha_num(const char *text);
int parse_int(const char *text, long long *out);
int in_range(long long value, long long low, long long high);
int kind_ok(const char *kind);
void copy_str(char *dst, size_t cap, const char *src);

void store_init(Store *store, long long budget);
int store_add(Store *store, const Unit *unit);
int store_index(const Store *store, const char *uid);
Unit *store_get(Store *store, const char *uid);
int store_remove(Store *store, const char *uid);
long long store_count_status(const Store *store, const char *status);
Snapshot snapshot_take(const Store *store);
void snapshot_free(Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

void history_init(History *history);
void history_clear(History *history);
void history_push(History *history, const Snapshot *snap);
int history_undo(History *history, Store *store);

void op_add(Store *store, char **args, int n, char *out);
void op_update(Store *store, char **args, int n, char *out);
void op_delete(Store *store, char **args, int n, char *out);
void op_step(Store *store, char **args, int n, char *out);
long long advance_store(Store *store);

void format_unit(const Unit *unit, char *out, size_t cap);
void op_list(Store *store, char **args, int n);
void op_query(Store *store, char **args, int n);

int rank_cmp(const Unit *a, const Unit *b);
long long best_power(const Unit *units, int n);
void op_top(Store *store, char **args, int n);

typedef struct {
    long long n_active;
    long long n_reserve;
    long long n_retired;
    long long sum_power;
    long long sum_cost;
    long long active_power;
} Agg;

Agg collect(const Store *store);
void op_eval(Store *store, char **args, int n);
void op_stats(Store *store, char **args, int n);

#endif
