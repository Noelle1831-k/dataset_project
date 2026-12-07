#ifndef TRIP_PLANNER_APP_H
#define TRIP_PLANNER_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROUTES 200
#define MAX_HISTORY 500
#define MAX_CITIES 400
#define CITY_LEN 16
#define TOKEN_LEN 24
#define MAX_TOKENS 16

typedef struct {
    int rid;
    char origin[CITY_LEN];
    char dest[CITY_LEN];
    long long distance;
    long long minutes;
    long long cost;
    long long traffic;
} Route;

typedef struct {
    Route routes[MAX_ROUTES];
    int count;
} Store;

typedef struct {
    char op[8];
    int has_before;
    int has_after;
    Route before;
    Route after;
} HistoryAction;

typedef struct {
    HistoryAction actions[MAX_HISTORY];
    int count;
} History;

int split_line(const char *line, char (*tokens)[TOKEN_LEN], int max_tokens);
int parse_range(const char *text, long long low, long long high,
                long long *value);
int valid_city(const char *token);
int is_mode(const char *mode);
int parse_route_args(char (*tokens)[TOKEN_LEN], int count, Route *route);

void store_init(Store *store);
Route *store_find(Store *store, int rid);
int store_has_capacity(const Store *store);
void store_insert(Store *store, const Route *route);
void store_remove(Store *store, int rid);
int store_city_count(const Store *store);

void history_record(History *history, const char *op,
                    const Route *before, const Route *after);
void history_undo(History *history, Store *store);

void add_route(Store *store, History *history,
               char (*tokens)[TOKEN_LEN], int count);
void update_route(Store *store, History *history,
                  char (*tokens)[TOKEN_LEN], int count);
void delete_route(Store *store, History *history,
                  char (*tokens)[TOKEN_LEN], int count);

long long edge_weight(const Route *route, const char *mode);
void list_routes(const Store *store, char (*tokens)[TOKEN_LEN], int count);
void plan_trip(const Store *store, char (*tokens)[TOKEN_LEN], int count);

void rank_routes(const Store *store, char (*tokens)[TOKEN_LEN], int count);

void stats_report(const Store *store);

#endif
