#ifndef TRAVEL_PLANNER_COMMON_H
#define TRAVEL_PLANNER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define KEY_LEN 16
#define MAX_ID 12
#define MAX_CODE 7
#define HISTORY_CAP 256

typedef enum {
    MODE_CAR = 0,
    MODE_RAIL,
    MODE_BUS,
    MODE_AIR,
    MODE_COUNT
} Mode;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_SYNTAX,
    ST_RANGE
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    char origin[MAX_CODE + 1];
    char dest[MAX_CODE + 1];
    Mode mode;
    int64_t distance;
    int64_t budget;
    int64_t priority;
    int64_t cost;
    int64_t minutes;
    int64_t score;
    int64_t over;
} Route;

typedef struct {
    char keys[MAX_TOKENS][KEY_LEN + 1];
    char values[MAX_TOKENS][TOKEN_LEN + 1];
    int count;
} Fields;

typedef struct {
    char text[MAX_TOKENS][TOKEN_LEN + 1];
    int count;
} Tokens;

typedef struct {
    char **rows;
    int count;
    int cap;
} Lines;

typedef struct {
    Route *items;
    int count;
    int cap;
} Registry;

typedef struct {
    Route *rows;
    int count;
} Snapshot;

typedef struct {
    Snapshot *slots;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry reg;
    Journal journal;
} Engine;

const char *st_code(StatusCode st);

StatusCode lex_tokenize(const char *line, Tokens *out);
StatusCode lex_decode_kv(const Tokens *tokens, Fields *out);
const char *fields_get(const Fields *fields, const char *key);
bool fields_has(const Fields *fields, const char *key);
StatusCode lex_allow_only(const Fields *fields, const char *const *allowed, int n);
StatusCode lex_require(const Fields *fields, const char *const *keys, int n);
StatusCode lex_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   bool required, int64_t fallback, int64_t *out);
StatusCode lex_id(const Fields *fields, const char *key, char *out, size_t cap);
StatusCode lex_code(const Fields *fields, const char *key, char *out, size_t cap);
StatusCode lex_mode(const Fields *fields, const char *key, Mode *out);
StatusCode lex_optional_mode(const Fields *fields, const char *key, Mode *out, bool *present);
StatusCode lex_optional_code(const Fields *fields, const char *key, char *out, bool *present);

const char *dom_mode_name(Mode mode);
int64_t dom_cost(Mode mode, int64_t distance);
int64_t dom_minutes(Mode mode, int64_t distance);
int64_t dom_score(const Route *route, int64_t cost, int64_t minutes);
void dom_refresh(Route *route);
StatusCode dom_build(const char *id, const char *origin, const char *dest, Mode mode,
                     int64_t distance, int64_t budget, int64_t priority, Route *out);
void dom_describe(const Route *route, char *buf, size_t cap);
void dom_item(const Route *route, char *buf, size_t cap);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
int reg_count(const Registry *reg);
bool reg_has(const Registry *reg, const char *id);
Route *reg_get(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Route *route);
StatusCode reg_replace(Registry *reg, const Route *route);
StatusCode reg_remove(Registry *reg, const char *id);
StatusCode reg_snapshot(const Registry *reg, Route **rows, int *count);
StatusCode reg_load(Registry *reg, const Route *rows, int count);
void reg_mode_counts(const Registry *reg, int64_t counts[MODE_COUNT]);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_push(Journal *journal, const Registry *reg);
StatusCode jrn_restore(Journal *journal, Registry *reg, size_t steps, size_t *undone);

void lines_init(Lines *lines);
void lines_free(Lines *lines);
StatusCode lines_push(Lines *lines, const char *text);

StatusCode ops_create(Engine *engine, const Fields *fields, Lines *out);
StatusCode ops_update(Engine *engine, const Fields *fields, Lines *out);
StatusCode ops_remove(Engine *engine, const Fields *fields, Lines *out);
StatusCode ops_rollback(Engine *engine, const Fields *fields, Lines *out);
StatusCode srch_plan(Engine *engine, const Fields *fields, Lines *out);
StatusCode srch_filter(Engine *engine, const Fields *fields, Lines *out);
StatusCode srch_leaderboard(Engine *engine, const Fields *fields, Lines *out);
StatusCode met_report(Engine *engine, const Fields *fields, Lines *out);

#endif
