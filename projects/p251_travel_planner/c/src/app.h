#ifndef TRAVEL_APP_H
#define TRAVEL_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 12
#define MAX_DIGITS 12
#define TOKEN_MAX 32
#define MAX_TOKENS 20
#define HISTORY_LIMIT 100
#define MODE_COUNT 4

typedef struct {
    char id[16];
    char src[16];
    char dst[16];
    char mode[8];
    int dist;
    int cost;
    int mins;
    int traffic;
} Leg;

typedef struct {
    int present;
    Leg leg;
} LegSlot;

typedef struct {
    char op[8];
    LegSlot before;
    LegSlot after;
} HistEntry;

typedef struct {
    Leg *legs;
    int count;
    int capacity;
    HistEntry history[HISTORY_LIMIT];
    int hist_count;
} Store;

typedef struct {
    long long mins;
    long long cost;
    long long score;
    int order;
    char path[64];
    char ids[40];
} Route;

int split_line(const char *line, char tokens[][TOKEN_MAX], int limit);
bool valid_name(const char *token);
bool parse_int(const char *token, long long *out);
bool parse_mode(const char *token);
bool parse_pref(const char *token);
const char *mode_at(int index);
void copy_text(char *dst, size_t cap, const char *src);

void store_init(Store *store);
void store_free(Store *store);
bool store_has(Store *store, const char *id);
Leg *store_get(Store *store, const char *id);
bool store_put(Store *store, const Leg *leg);
bool store_drop(Store *store, const char *id);
Leg *store_all(Store *store, int *out_count);

void record_mutation(Store *store, const char *op, const Leg *before, const Leg *after);
void cmd_undo(Store *store, char tokens[][TOKEN_MAX], int argc);

void cmd_add(Store *store, char tokens[][TOKEN_MAX], int argc);
void cmd_update(Store *store, char tokens[][TOKEN_MAX], int argc);
void cmd_delete(Store *store, char tokens[][TOKEN_MAX], int argc);
void cmd_list(Store *store, char tokens[][TOKEN_MAX], int argc);
void cmd_plan(Store *store, char tokens[][TOKEN_MAX], int argc);
void cmd_rank(Store *store, char tokens[][TOKEN_MAX], int argc);
void cmd_stats(Store *store, char tokens[][TOKEN_MAX], int argc);
void dispatch(Store *store, char tokens[][TOKEN_MAX], int count);

#endif
