#ifndef TRAFFIC_COMMON_H
#define TRAFFIC_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 64
#define LEX_MAX_TOKEN 64
#define ID_LEN 17
#define CAPACITY_PER_LANE 1800
#define MAX_CONGESTION_BPS 20000
#define ALERT_BPS 7500
#define JOURNAL_LIMIT 1000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX,
               ST_EXISTS, ST_NO_ROUTE, ST_NO_HISTORY } StatusCode;
typedef enum { MODE_FASTEST = 0, MODE_SHORTEST, MODE_BALANCED } TravelMode;

typedef struct {
    char id[ID_LEN];
    char source[ID_LEN];
    char target[ID_LEN];
    int64_t distance;
    int64_t base;
    int64_t lanes;
    int64_t flow;
    int64_t accidents;
    int closed;
} Road;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    char keys[LEX_MAX_TOKENS][32];
    char values[LEX_MAX_TOKENS][LEX_MAX_TOKEN];
    int count;
} KeyValues;

typedef struct {
    Road *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    Road *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *states;
    int count;
    int capacity;
} Journal;

typedef struct {
    int64_t total;
    int64_t open;
    int64_t closed;
} Counts;

const char *status_name(StatusCode status);
void lex_upper(char *text);
void lex_split(char *line, TokenList *out);
StatusCode lex_parse_kv(const TokenList *tokens, const char *const *allowed, int allowed_count,
                        KeyValues *out);
const char *lex_kv_get(const KeyValues *kv, const char *key);
StatusCode lex_decode_id(const char *text, char out[ID_LEN]);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_mode(const char *text, TravelMode *out);
const char *mode_name(TravelMode mode);

StatusCode dom_build(Road *road, const char *id, const char *source, const char *target,
                     int64_t distance, int64_t base, int64_t lanes);
int64_t dom_capacity(const Road *road);
int64_t dom_congestion(const Road *road);
int64_t dom_minutes(const Road *road);
const char *dom_status(const Road *road);
const char *dom_alert(const Road *road);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Road *road);
Road *reg_find(Registry *registry, const char *id);
StatusCode reg_remove(Registry *registry, const char *id);
Road **reg_ordered(const Registry *registry, int *count);
Counts reg_counts(const Registry *registry);
StatusCode reg_snapshot(const Registry *registry, Snapshot *out);
void reg_snapshot_free(Snapshot *snapshot);
StatusCode reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_remember(Journal *journal, const Registry *registry);
void jrn_discard(Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int64_t *roads);

StatusCode ops_register(Registry *registry, const TokenList *args, char *out, size_t cap);
StatusCode ops_update(Registry *registry, const TokenList *args, char *out, size_t cap);
StatusCode ops_remove(Registry *registry, const TokenList *args, char *out, size_t cap);
StatusCode ops_route(Registry *registry, const TokenList *args, char *out, size_t cap);
int64_t ops_edge_cost(const Road *road, TravelMode mode);

StatusCode srch_filter(Registry *registry, const TokenList *args, char *out, size_t cap);
Road **srch_top(const Registry *registry, int limit, int *count);
void srch_top_free(Road **rows);
StatusCode srch_render_top(const Registry *registry, int limit, char *out, size_t cap);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(int64_t *values, int count);
int64_t met_percentile(int64_t *values, int count, int percent);
StatusCode met_report(Registry *registry, char *out, size_t cap);
#endif
