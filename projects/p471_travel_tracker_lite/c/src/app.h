#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRIPS 64
#define TODAY 1000
#define FLAG_BUDGET 200000LL
#define FLAG_SCORE 50
#define FLAG_HORIZON 14
#define MAX_DAY 3650
#define MAX_BUDGET 10000000LL
#define MAX_SCORE 100
#define ID_MAX 16
#define DEST_MAX 16
#define ACT_MAX 12
#define MAX_ACTS 8
#define MAX_TOKEN 128
#define MAX_TOKENS 16
#define MAX_LINE 1024

typedef struct {
    char id[ID_MAX + 1];
    char dest[DEST_MAX + 1];
    int start;
    int end;
    long long budget;
    int score;
    int nacts;
    char acts[MAX_ACTS][ACT_MAX + 1];
} Trip;

typedef struct {
    Trip trips[MAX_TRIPS];
    int count;
} Snapshot;

typedef struct {
    Trip trips[MAX_TRIPS];
    int count;
    Snapshot stack[MAX_TRIPS];
    int depth;
} Store;

/* parser.c */
int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool valid_token(const char *text, int limit);
bool parse_int(const char *text, long long *out);
bool parse_bounded(const char *text, long long low, long long high, long long *out);
int parse_activities(const char *text, char acts[MAX_ACTS][ACT_MAX + 1], bool *ok);

/* store.c */
void store_init(Store *store);
int find_index(const Store *store, const char *tid);
Trip *get_trip(Store *store, const char *tid);
void clone_trip(const Trip *src, Trip *dst);
bool add_trip(Store *store, const Trip *trip);
bool remove_at(Store *store, int idx);
const char *status_of(const Trip *trip);
int duration_of(const Trip *trip);
bool is_flagged(const Trip *trip);

/* mutations.c */
const char *mut_add(Store *store, char args[][MAX_TOKEN], int nargs);
const char *mut_upd(Store *store, char args[][MAX_TOKEN], int nargs);
const char *mut_del(Store *store, char args[][MAX_TOKEN], int nargs);

/* history.c */
bool hist_push(Store *store);
const char *hist_undo(Store *store, int steps);

/* query.c */
const char *normalize_mode(const char *text);
bool matches(const Trip *trip, const char *mode);
int select_trips(Store *store, const char *mode, Trip **out, int max);
void format_trip(const Trip *trip, char *out, size_t size);
void render_list(Store *store, const char *mode);

/* ranking.c */
int select_top(Store *store, int k, Trip **out, int max);
void render_top(Store *store, int k);

/* analytics.c */
long long median_of(const long long *values, int count);
int outlier_count(const Store *store, long long median);
void favorite_activity(const Store *store, char *name, size_t size, long long *count);
void render_stats(const Store *store);

#endif
