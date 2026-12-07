#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROUTES 2048
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 32
#define MAX_ID_LEN 16
#define MAX_CODE_LEN 12
#define HISTORY_CAP 32
#define MAX_HOPS 8
#define MAX_PATH_TEXT 256
#define PLAN_LIMIT 1000000LL

typedef struct Route {
    char rid[MAX_ID_LEN + 1];
    char mode[8];
    char src[MAX_CODE_LEN + 1];
    char dst[MAX_CODE_LEN + 1];
    long long dist;
    long long dur;
    long long cost;
    int seq;
} Route;

typedef struct Record {
    char kind[8];
    char rid[MAX_ID_LEN + 1];
    Route saved;
    int has_route;
    long long prev_dist;
    long long prev_dur;
    long long prev_cost;
} Record;

typedef struct History {
    Record items[HISTORY_CAP];
    int count;
} History;

typedef struct Store {
    Route items[MAX_ROUTES];
    int count;
    int stamp;
    History history;
} Store;

typedef struct AdjTable {
    Route edges[MAX_ROUTES];
    int count;
} AdjTable;

typedef struct Stats {
    long long count;
    long long total_dist;
    long long total_dur;
    long long total_cost;
    long long mean_cost;
    long long median_cost;
    long long outliers;
} Stats;

/* parser module */
int split_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LEN]);
bool is_ascii_alnum(char ch);
bool is_code(const char *token);
bool is_ident(const char *token);
bool parse_int(const char *token, long long *value);
int parse_bounded(const char *token, long long low, long long high, long long *value);
void upper_copy(const char *src, char *dst, int cap);
const char *parse_mode(const char *token);

/* store module */
void store_init(Store *state);
int store_next_stamp(Store *state);
int store_count(const Store *state);
Route *store_get(Store *state, const char *rid);
const Route *store_get_const(const Store *state, const char *rid);
int store_put(Store *state, const Route *route);
int store_drop(Store *state, const char *rid);

/* history module */
void history_push(History *history, const Record *record);
int history_pop(History *history, Record *out);
int history_size(const History *history);
void history_describe(const History *history, char *out, int cap);
void replay(Store *state, const Record *record, char *out, int cap);
void undo(Store *state, char *out, int cap);

/* mutations module */
void add_route(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
               char *out, int cap);
void update_route(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                  char *out, int cap);
void delete_route(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                  char *out, int cap);

/* query module */
int collect_routes(const Store *state, const char *mode, Route *out, int cap);
int collect_by_duration(const Store *state, long long max_min, Route *out, int cap);
void build_adjacency(const Store *state, AdjTable *table);
void plan_trip(Store *state, const char *src, const char *dst, long long max_min,
               long long budget, char *out, int cap);

/* ranking module */
long long pace_score(const Route *route);
void rank_command(Store *state, const char *mode, long long limit, char *out, int cap);

/* analytics module */
Stats compute_stats(const Route *routes, int count);
void format_stats(const char *mode, const Stats *result, char *out, int cap);
void stats_command(Store *state, const char *mode, char *out, int cap);

#endif
