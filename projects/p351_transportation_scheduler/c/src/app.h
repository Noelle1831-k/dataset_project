#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROUTES 1024
#define MAX_HISTORY 1024
#define NAME_LEN 32
#define MODE_LEN 8

#define KIND_ADD 0
#define KIND_UPDATE 1
#define KIND_DELETE 2

typedef struct {
    char id[NAME_LEN];
    char origin[NAME_LEN];
    char destination[NAME_LEN];
    char mode[MODE_LEN];
    int distance;
    int duration;
    int cost;
    int traffic;
} Route;

typedef struct {
    Route routes[MAX_ROUTES];
    int count;
} Store;

typedef struct {
    int kind;
    Route route;
} HistoryOp;

typedef struct {
    HistoryOp ops[MAX_HISTORY];
    int top;
} History;

int tokenize_line(char *line, char **tokens, int max_tokens);
bool parse_integer(const char *text, long long *value);
bool parse_int_token(const char *text, long long low, long long high, int *value);
bool valid_name(const char *text);
bool valid_mode(const char *text);
int mode_rank(const char *mode);

int store_find_index(Store *store, const char *id);
Route *store_find(Store *store, const char *id);
int store_add(Store *store, const Route *route);
int store_remove(Store *store, const char *id);
int store_count(const Store *store);
int effective_time(const Route *route);
void route_copy(Route *dest, const Route *src);

int mutation_add(Store *store, History *history, const Route *route);
int mutation_update(Store *store, History *history, const char *id, int duration, int cost, int traffic);
int mutation_delete(Store *store, History *history, const char *id);

int history_push(History *history, int kind, const Route *route);
int history_undo(Store *store, History *history, char *message, size_t size);

bool query_matches(const Route *route, const char *origin, const char *destination, int max_cost);
int query_select(Store *store, const char *origin, const char *destination, int max_cost, Route **out, int cap);
void route_render(const Route *route, char *buffer, size_t size);

long long ranking_score(const Route *route, int effective);
int ranking_top(Store *store, const char *origin, const char *destination, int max_cost, int limit, Route **out, int cap);
void ranking_option(int position, const Route *route, char *buffer, size_t size);

void analytics_print(const Store *store, const char *scope);

#endif
