#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 16
#define ID_LEN 24
#define MAX_TOKEN 12
#define TOKEN_LEN 40
#define MAX_STOPS 128
#define MAX_ROUTES 512
#define MAX_HISTORY 512
#define MAX_HOPS 12
#define MAX_MINUTES 100000
#define MAX_FARE 100000
#define MAX_DIST 100000

typedef struct {
    char id[ID_LEN];
    int zone;
} Stop;

typedef struct {
    char id[ID_LEN];
    char from[ID_LEN];
    char to[ID_LEN];
    int minutes;
    int fare;
    int dist;
} Route;

typedef struct {
    Stop stops[MAX_STOPS];
    int stop_count;
    Route routes[MAX_ROUTES];
    int route_count;
} Store;

enum { HIST_STOP_ADD = 0, HIST_ROUTE_ADD = 1, HIST_ROUTE_UPD = 2, HIST_ROUTE_DEL = 3 };

typedef struct {
    int kind;
    char id[ID_LEN];
    Route route;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int valid;
    int totals[4];
    char path[MAX_HOPS][ID_LEN];
    int path_len;
} PlanState;

typedef struct {
    char tokens[MAX_TOKEN][TOKEN_LEN];
    int count;
} Tokens;

enum { METRIC_OUT = 0, METRIC_IN = 1, METRIC_REACH = 2 };
enum { CRIT_TIME = 0, CRIT_FARE = 1, CRIT_DIST = 2 };

int tokenize_line(const char *line, Tokens *tokens);
bool is_comment(const Tokens *tokens);
bool parse_integer(const char *token, int *value);
bool in_range(int value, int low, int high);
bool valid_id(const char *token);
void upper_copy(const char *source, char *target, size_t target_size);
int criterion_from_text(const char *text);
int metric_from_text(const char *text);

void copy_id(char *target, const char *source);
int store_find_stop(const Store *store, const char *stop_id);
int store_find_route(const Store *store, const char *route_id);
bool store_has_stop(const Store *store, const char *stop_id);
bool store_has_route(const Store *store, const char *route_id);
const Route *store_get_route(const Store *store, const char *route_id);
bool store_add_stop(Store *store, const char *stop_id, int zone);
int store_remove_stop(Store *store, const char *stop_id);
bool store_add_route(Store *store, const Route *route);
bool store_remove_route(Store *store, const char *route_id);
int store_out_degree(const Store *store, const char *stop_id);
int store_in_degree(const Store *store, const char *stop_id);
int store_zone_count(const Store *store);

const char *parse_route_numbers(const char *minutes_token, const char *fare_token,
                                const char *dist_token, Route *target);
const char *mutation_stop_add(Store *store, History *history, const Tokens *tokens);
const char *mutation_route_add(Store *store, History *history, const Tokens *tokens);
const char *mutation_route_upd(Store *store, History *history, const Tokens *tokens);
const char *mutation_route_del(Store *store, History *history, const Tokens *tokens);

void history_record(History *history, int kind, const char *id, const Route *route);
const char *history_kind_name(int kind);
const char *history_undo(History *history, Store *store);

bool plan_journey(const Store *store, const char *source, const char *destination,
                  int criterion, int max_hops, PlanState *result);
int query_departures(const Store *store, const char *stop_id, int max_minutes,
                     Route *rows, int capacity);

int ranking_metric(const Store *store, const char *stop_id, int metric);
int ranking_top_stops(const Store *store, int k, int metric, char ids[][ID_LEN],
                      int *values, int capacity);

void analytics_summarize(const Store *store, char *report, size_t report_size);

void dispatch_command(FILE *output, Store *store, History *history, const Tokens *tokens);
int run_stream(FILE *input, FILE *output);

#endif
