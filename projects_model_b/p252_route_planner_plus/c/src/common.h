#ifndef ROUTE_PLANNER_COMMON_H
#define ROUTE_PLANNER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ROUTE_ID_MAX 16
#define TOKEN_MAX 24
#define FIELD_MAX 8
#define PLAN_LIMIT_MAX 20
#define LINE_MAX_BYTES 4096

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

extern char g_error_code[24];
int cli_fail(const char *code);

typedef struct {
    char *items[TOKEN_MAX];
    size_t count;
} TokenList;

typedef struct {
    char *positionals[FIELD_MAX];
    size_t npos;
    char *keys[FIELD_MAX];
    char *values[FIELD_MAX];
    size_t nfields;
} Parsed;

typedef struct {
    char rid[ROUTE_ID_MAX + 1];
    char mode[5];
    int64_t distance;
    int64_t traffic;
    int64_t cost;
} Route;

typedef struct {
    Route *items;
    size_t count;
    size_t capacity;
    char (*order)[ROUTE_ID_MAX + 1];
    size_t order_count;
    size_t order_capacity;
} Registry;

typedef struct {
    int action;
    char rid[ROUTE_ID_MAX + 1];
    bool has_before;
    Route before;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    size_t eligible_count;
    Route chosen[PLAN_LIMIT_MAX];
    size_t chosen_count;
} PlanResult;

int lex_split(char *line, TokenList *tokens);
int lex_partition(const TokenList *tokens, size_t start, Parsed *parsed);
int lex_uint(const char *raw, int64_t low, int64_t high, int64_t *out);
int lex_id(const char *raw, const char **out);
int lex_require(const Parsed *parsed, const char *const *required, size_t count);
const char *lex_field(const Parsed *parsed, const char *key);

int dom_parse_mode(const char *raw, char *out);
int dom_build(const char *rid, const char *mode, int64_t distance,
              int64_t traffic, int64_t cost, Route *out);
int64_t dom_minutes(const Route *route);
int64_t dom_score(const Route *route);
int dom_render(const Route *route, int64_t rank, char *out, size_t capacity);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_has(const Registry *registry, const char *rid);
const Route *reg_get(const Registry *registry, const char *rid);
int reg_put(Registry *registry, const Route *route);
bool reg_remove(Registry *registry, const char *rid);
size_t reg_count(const Registry *registry);
Route *reg_snapshot(const Registry *registry, size_t *count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_record(Journal *journal, int action, const Route *before,
               const char *rid);
int64_t jrn_rollback(Journal *journal, int64_t steps, Registry *registry);
size_t jrn_depth(const Journal *journal);

int srch_select(const Route *routes, size_t count, int64_t budget,
                bool has_mode, const char *mode, int64_t maxdistance,
                int64_t maxtraffic, int64_t limit, PlanResult *result);
int srch_render(const PlanResult *result, int64_t budget, char *out,
                size_t capacity);

int met_report(const Route *routes, size_t count, char *out, size_t capacity);

int ops_register(Registry *registry, Journal *journal, const Parsed *parsed,
                 char *out, size_t capacity);
int ops_update(Registry *registry, Journal *journal, const Parsed *parsed,
               char *out, size_t capacity);
int ops_remove(Registry *registry, Journal *journal, const Parsed *parsed,
               char *out, size_t capacity);
int ops_inspect(Registry *registry, const Parsed *parsed, char *out,
                size_t capacity);
int ops_plan(Registry *registry, const Parsed *parsed, char *out,
             size_t capacity);
int ops_rollback(Registry *registry, Journal *journal, const Parsed *parsed,
                 char *out, size_t capacity);
int ops_report(Registry *registry, char *out, size_t capacity);

#endif
