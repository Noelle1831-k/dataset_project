#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRIPS 512
#define MAX_TOKENS 10
#define TOKEN_LEN 40
#define NAME_LEN 17
#define DEST_LEN 25
#define STACK_LIMIT 500
#define PLAN_EPOCH 2026

typedef struct {
    char id[NAME_LEN];
    char dest[DEST_LEN];
    long long year;
    long long days;
    long long rating;
    long long cost;
} Trip;

typedef struct {
    Trip trips[MAX_TRIPS];
    int count;
} Store;

typedef struct {
    char kind[8];
    Trip snapshot;
    bool active;
} Action;

typedef struct {
    Action entries[STACK_LIMIT];
    int count;
} History;

typedef enum {
    ERR_NONE = 0,
    ERR_SYNTAX,
    ERR_ARG,
    ERR_DUP,
    ERR_NOTFOUND,
    ERR_EMPTY,
    ERR_DOMAIN,
    ERR_RANGE
} ErrCode;

const char *err_text(ErrCode code);
void print_error(ErrCode code);

int is_space_char(char ch);
int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int(const char *token, long long *out);
int valid_name(const char *token, int limit);
int in_bounds(const char *field, long long value);
ErrCode validate_add(char tokens[][TOKEN_LEN], int count, Trip *trip);
ErrCode validate_field(const char *field, const char *token,
                       char *text_out, long long *num_out);

void store_init(Store *store);
int store_size(const Store *store);
int store_has(const Store *store, const char *id);
Trip *store_get(Store *store, const char *id);
bool store_add(Store *store, const Trip *trip);
bool store_put(Store *store, const Trip *trip);
bool store_remove(Store *store, const char *id);
int store_ordered(const Store *store, Trip *out, int max);

void history_init(History *history);
void history_push(History *history, const char *kind, const Trip *trip);
ErrCode history_undo(History *history, Store *store, char *affected);

ErrCode apply_add(Store *store, History *history, const Trip *trip);
ErrCode apply_update(Store *store, History *history, const char *id,
                     const char *field, const char *text_value, long long num_value);
ErrCode apply_delete(Store *store, History *history, const char *id);
void handle_add(Store *store, History *history, char tokens[][TOKEN_LEN], int count);
void handle_update(Store *store, History *history, char tokens[][TOKEN_LEN], int count);
void handle_delete(Store *store, History *history, char tokens[][TOKEN_LEN], int count);
void handle_undo(Store *store, History *history, char tokens[][TOKEN_LEN], int count);

void format_trip(const Trip *trip, char *out, size_t size);
ErrCode parse_filter(char tokens[][TOKEN_LEN], int count, int *mode, long long *value);
int select_trips(Store *store, int mode, long long value, Trip *out, int max);
void handle_list(Store *store, char tokens[][TOKEN_LEN], int count);

long long score(const Trip *trip);
int ranked(Store *store, Trip *out, int max);
void handle_rank(Store *store, char tokens[][TOKEN_LEN], int count);

int distinct_years(const Trip *trips, int count);
long long median_rating(const Trip *trips, int count);
int best_trip(const Trip *trips, int count);
void handle_stats(Store *store, char tokens[][TOKEN_LEN], int count);
int planned_trips(Store *store, Trip *out, int max);
void handle_plan(Store *store, char tokens[][TOKEN_LEN], int count);

#endif
