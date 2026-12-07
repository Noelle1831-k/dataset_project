#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_ROADS 2000
#define MAX_HISTORY 10000
#define MAX_NODE 10000

typedef struct Road {
    char id[MAX_ID + 1];
    int a;
    int b;
    int distance;
    int traffic;
    int quality;
} Road;

typedef struct Store {
    Road roads[MAX_ROADS];
    int count;
} Store;

typedef struct HistoryEntry {
    int action;
    Road road;
} HistoryEntry;

typedef struct History {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct RouteArgs {
    int src;
    int dst;
} RouteArgs;

typedef struct RankArgs {
    int limit;
    int min_quality;
    int max_traffic;
} RankArgs;

typedef struct RankRow {
    int position;
    Road road;
    int road_score;
} RankRow;

typedef struct Stats {
    int roads;
    int nodes;
    long long total;
    long long average;
    int minimum;
    int maximum;
    int incidents;
    int components;
} Stats;

const char *parse_add(char **args, int n, Road *out);
const char *parse_update(char **args, int n, Road *out);
const char *parse_delete(char **args, int n, char *id);
const char *parse_route(char **args, int n, RouteArgs *out);
const char *parse_rank(char **args, int n, RankArgs *out);

Road *store_get(Store *store, const char *id);
int store_put(Store *store, const Road *road);
int store_remove(Store *store, const char *id);
int store_count(const Store *store);

const char *add_road(Store *store, History *history, const Road *road);
const char *update_road(Store *store, History *history, const Road *update);
const char *delete_road(Store *store, History *history, const char *id);

int record_action(History *history, int action, const Road *road);
int undo(Store *store, History *history, char *action, char *id);

long long edge_cost(const Road *road);
int matches_filters(const Road *road, int min_quality, int max_traffic);
int is_incident(const Road *road);
int shortest_path(const Store *store, int src, int dst, long long *cost,
    int *hops, int *path, int *path_len, const char **error);

int road_score(const Road *road);
int rank_roads(const Store *store, int limit, int min_quality, int max_traffic,
    RankRow *rows);

Stats network_stats(const Store *store);

#endif
