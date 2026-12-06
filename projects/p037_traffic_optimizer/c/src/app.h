#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_ROADS 4096
#define MAX_NODE 1000
#define MAX_ARGS 16
#define MAX_PATH_LEN 6144
#define MAX_HISTORY 8192
#define INF_HOPS 1000000000
#define INF_COST (LLONG_MAX / 4)

struct Road {
    int road_id;
    int src;
    int dst;
    int distance;
    int speed;
    int congestion;
    int accidents;
    bool active;
};

struct Store {
    struct Road roads[MAX_ROADS];
    int count;
};

struct HistoryEntry {
    int action;
    int road_index;
    int congestion;
    int accidents;
};

struct History {
    struct HistoryEntry entries[MAX_HISTORY];
    int count;
};

struct Route {
    long long cost;
    long long distance;
    long long time;
    int hops;
    char path[MAX_PATH_LEN];
    int roads[MAX_NODE + 1];
    int road_count;
    bool found;
};

int parse_line(char *line, char **command, char **args, int *argc);
int parse_int_token(const char *token, long long *value);
int parse_ints(char **args, int argc, long long *values);
int in_range(long long value, long long low, long long high);
int valid_mode(const char *mode);
int argument_count(int argc, int expected);
void set_output(char *out, size_t cap, const char *text);
void append_output(char *out, size_t cap, const char *format, ...);

int store_find(const struct Store *store, int road_id);
int store_find_any(const struct Store *store, int road_id);
int store_add(struct Store *store, const struct Road *road);
void store_deactivate(struct Store *store, int index);
void store_activate(struct Store *store, int index);

void history_record_add(struct History *history, int road_index);
void history_record_update(struct History *history, int road_index, int congestion, int accidents);
void history_record_delete(struct History *history, int road_index);
int history_undo(struct History *history, struct Store *store);

void cmd_add(struct Store *store, struct History *history, char **args, int argc,
             char *out, size_t cap);
void cmd_update(struct Store *store, struct History *history, char **args, int argc,
                char *out, size_t cap);
void cmd_del(struct Store *store, struct History *history, char **args, int argc,
             char *out, size_t cap);
void cmd_undo(struct Store *store, struct History *history, char *out, size_t cap);

void cmd_list(struct Store *store, char **args, int argc, char *out, size_t cap);
long long edge_time(const struct Road *road);
long long edge_cost(const struct Road *road, const char *mode);
void best_route(struct Store *store, int start, int finish, const char *mode,
                struct Route *route);
void cmd_route(struct Store *store, char **args, int argc, char *out, size_t cap);
void cmd_alt(struct Store *store, char **args, int argc, char *out, size_t cap);
void cmd_stats(struct Store *store, char **args, int argc, char *out, size_t cap);
void dispatch(struct Store *store, struct History *history, const char *command,
              char **args, int argc, char *out, size_t cap);

#endif
