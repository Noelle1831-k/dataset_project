#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MODE_COUNT 4
#define MAX_VALUE 1000000000LL
#define MAX_STOP_LEN 15
#define NAME_LEN 20
#define CAPACITY 8192
#define HISTORY_CAP 20000
#define TOKEN_MAX 32
#define MAX_TOKENS 10

typedef struct {
    int id;
    int mode;
    char src[NAME_LEN];
    char dst[NAME_LEN];
    long long dist;
    long long dur;
} Leg;

typedef struct {
    Leg legs[CAPACITY];
    int size;
    int next_id;
} Store;

typedef struct {
    int kind;
    int leg_id;
    Leg snapshot;
    long long old_dist;
    long long old_dur;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_CAP];
    int size;
} History;

typedef struct {
    long long dur;
    long long dist;
    int ids[2];
    int count;
    bool found;
} RouteResult;

int tokenize_line(const char *line, char tokens[][TOKEN_MAX]);
bool token_is_digits(const char *text);
bool parse_uint(const char *text, long long *out);
int parse_mode(const char *text);
const char *mode_name(int code);
bool valid_stop(const char *text);

void store_init(Store *store);
int store_size(const Store *store);
Leg *store_find(Store *store, int leg_id);
Leg *store_alloc(Store *store, int mode, const char *src, const char *dst, long long dist, long long dur);
bool store_drop(Store *store, int leg_id);
void store_restore(Store *store, const Leg *leg);
int store_ordered(const Store *store, Leg *out, int cap);
int store_by_mode(const Store *store, int mode, Leg *out, int cap);
bool store_touch(Store *store, int leg_id, long long dist, long long dur);

void history_init(History *history);
void history_record_add(History *history, const Leg *leg);
void history_record_update(History *history, const Leg *leg);
void history_record_delete(History *history, const Leg *leg);
bool history_undo(History *history, Store *store, int *out_id);

const char *mutate_add(Store *store, History *history, int mode, const char *src, const char *dst, long long dist, long long dur, int *out_id);
const char *mutate_update(Store *store, History *history, int leg_id, long long dist, long long dur, int *out_id);
const char *mutate_delete(Store *store, History *history, int leg_id, int *out_id);

int query_list(const Store *store, int mode, long long limit, Leg *out, int cap);
bool query_route(const Store *store, const char *src, const char *dst, RouteResult *out);

long long rank_speed_bp(const Leg *leg);
bool rank_faster(const Leg *left, const Leg *right);
int rank_top(const Store *store, int mode, long long k, Leg *out, int cap);

void analytics_mode_line(const Store *store, int mode, char *out, size_t cap);
void analytics_total_line(const Store *store, char *out, size_t cap);

int main(void);

#endif
