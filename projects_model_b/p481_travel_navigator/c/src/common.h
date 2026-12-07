#ifndef TRAVEL_COMMON_H
#define TRAVEL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_NAME 20
#define MAX_TOKEN 80
#define MAX_PAIRS 16
#define MAX_PATH 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_BAD_MODE,
    ST_BOUNDS,
    ST_FIELD,
    ST_VERSION,
    ST_NO_ROUTE,
    ST_SYNTAX,
} StatusCode;

typedef struct {
    char id[MAX_NAME + 1];
    char src[MAX_NAME + 1];
    char dst[MAX_NAME + 1];
    char mode[8];
    int64_t minutes;
    int64_t km;
    int64_t cost;
    int64_t safety;
} Route;

typedef struct {
    char items[MAX_PAIRS][MAX_TOKEN];
    int count;
} TokenVec;

typedef struct {
    char key[32];
    char value[MAX_TOKEN];
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    int count;
} PairMap;

typedef struct {
    Route *items;
    size_t len;
    size_t cap;
} RouteVec;

typedef struct {
    Route *items;
    size_t len;
    size_t cap;
    size_t adds;
    size_t updates;
    size_t removes;
} Registry;

typedef enum {
    J_ADD = 0,
    J_UPDATE,
    J_REMOVE,
} JournalOp;

typedef struct {
    JournalOp op;
    Route route;
    char id[MAX_NAME + 1];
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal journal;
} Ops;

typedef struct {
    int64_t count;
    int64_t total_minutes;
    int64_t total_km;
    int64_t total_cost;
    int64_t mean_minutes;
    int64_t median_minutes;
    int64_t p90_minutes;
    int64_t min_minutes;
    int64_t max_minutes;
} Stats;

typedef struct {
    StatusCode status;
    size_t matched;
    RouteVec shown;
} FilterResult;

typedef struct {
    StatusCode status;
    RouteVec legs;
} PlanResult;

const char *err_text(StatusCode status);

int lex_tokenize(const char *line, TokenVec *tokens);
bool lex_parse_pairs(const TokenVec *tokens, PairMap *pairs);
const char *pair_get(const PairMap *pairs, const char *key);
bool pair_has(const PairMap *pairs, const char *key);
bool lex_parse_uint(const char *text, int64_t low, int64_t high,
                    int64_t *out);
bool lex_valid_name(const char *text);
void lex_upper(char *text);
void lex_lower(char *text);

bool dom_valid_mode(const char *mode);
bool dom_field_limits(const char *field, int64_t *low, int64_t *high);
bool dom_build(Route *route, const char *id, const char *src,
               const char *dst, const char *mode, int64_t minutes,
               int64_t km, int64_t cost, int64_t safety,
               StatusCode *status);
bool dom_replace_number(Route *route, const char *field, int64_t value,
                         StatusCode *status);
bool dom_replace_mode(Route *route, const char *mode, StatusCode *status);

void rv_init(RouteVec *vec);
bool rv_push(RouteVec *vec, const Route *route);
void rv_free(RouteVec *vec);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Route *route);
bool reg_upsert(Registry *registry, const Route *route);
Route *reg_find(Registry *registry, const char *id);
const Route *reg_find_const(const Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record_add(Journal *journal, const Route *route);
bool jrn_record_update(Journal *journal, const Route *route);
bool jrn_record_remove(Journal *journal, const char *id);
size_t jrn_version(const Journal *journal);
StatusCode jrn_restore(Registry *registry, Journal *journal, int64_t target);

void ops_init(Ops *ops, Registry *registry);
void ops_free(Ops *ops);
void ops_dispatch(Ops *ops, const char *command, const PairMap *pairs);

void srch_filter(const Registry *registry, const PairMap *query,
                 FilterResult *result);
void srch_free_filter(FilterResult *result);
void srch_plan(const Registry *registry, const char *src, const char *dst,
               const char *mode, bool use_mode, PlanResult *result);
void srch_free_plan(PlanResult *result);

Stats met_evaluate(const Route *routes, size_t count);
void met_print_route(const char *prefix, const Route *route);
void met_print_stats(const Route *routes, size_t count);
void met_print_plan(const char *src, const char *dst, const Route *legs,
                    size_t count);

#endif
