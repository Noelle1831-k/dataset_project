#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_MAX 25
#define MODE_MAX 8
#define LABEL_MAX 48
#define HISTORY_LIMIT 256
#define SCORE_CAP 1000000000

typedef struct {
    char id[TOKEN_MAX];
    char mode[MODE_MAX];
    char origin[TOKEN_MAX];
    char dest[TOKEN_MAX];
    int dist;
    int minutes;
    int cost;
    int traffic;
} Route;

typedef struct {
    Route *items;
    int count;
    int capacity;
} Store;

typedef struct {
    char label[LABEL_MAX];
    Route *items;
    int count;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int capacity;
    int limit;
} History;

/* parser.c */
char upper_char(char ch);
void upper_copy(char *dst, const char *src, int cap);
int valid_token(const char *text);
int parse_int(const char *text, long long *out);
int parse_bounded(const char *text, int low, int high, int *out,
                  const char **error);
int mode_code(const char *text);
int mode_ok(const char *text);
int field_index(const char *text);
int parse_route_args(char **args, int nargs, Route *out, const char **error);
void set_error(char *out, int cap, const char *code);

/* store.c */
void store_init(Store *store);
void store_free(Store *store);
Route *store_find(Store *store, const char *id);
int store_has(Store *store, const char *id);
void store_put(Store *store, const Route *route);
int store_remove(Store *store, const char *id);
int store_count(Store *store);
int store_sorted(Store *store, Route **out, int cap);

/* history.c */
void history_init(History *history, int limit);
void history_free(History *history);
void history_remember(History *history, const char *label, Store *store);
int history_undo(History *history, Store *store, char *label, int cap);
int history_depth(History *history);

/* ranking.c */
int compute_score(const Route *route);
int route_less(const Route *a, const Route *b);
void sort_routes(Route **items, int count);
int collect_mode(Store *store, const char *mode, Route **out, int cap);
int top_routes(Store *store, const char *mode, int limit, Route **out,
               int cap);

/* query.c */
int route_matches(const Route *route, const char *mode, int max_score);
int select_routes(Store *store, const char *mode, int max_score, Route **out,
                  int cap);
void format_route(const Route *route, char *out, int cap);

/* mutations.c */
int add_route(Store *store, History *history, char **args, int nargs,
              char *out, int cap);
int update_route(Store *store, History *history, char **args, int nargs,
                 char *out, int cap);
int delete_route(Store *store, History *history, char **args, int nargs,
                 char *out, int cap);

/* analytics.c */
void stats_line(Store *store, const char *mode, char *out, int cap);

#endif
