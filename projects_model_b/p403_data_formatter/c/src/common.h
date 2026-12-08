#ifndef FORMATTER_COMMON_H
#define FORMATTER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define FMT_MAX_ID 32
#define FMT_MAX_COL_NAME 16
#define FMT_MAX_COLS 8
#define FMT_MAX_SNAPSHOTS 128
#define FMT_MAX_PARAMS 8
#define FMT_KEY_SIZE 24
#define FMT_VAL_SIZE 160
#define FMT_TOKEN_SIZE 33
#define FMT_CMD_SIZE 20
#define FMT_CELL_LIMIT 1000000000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_SYNTAX,
    ST_MEMORY
} StatusCode;

typedef struct {
    char keys[FMT_MAX_PARAMS][FMT_KEY_SIZE];
    char vals[FMT_MAX_PARAMS][FMT_VAL_SIZE];
    size_t count;
} Params;

typedef struct {
    char command[FMT_CMD_SIZE];
    Params params;
} ParsedLine;

typedef struct {
    char items[FMT_MAX_COLS][FMT_TOKEN_SIZE];
    size_t count;
} TokenList;

typedef struct {
    int64_t *cells;
    size_t nrows;
    int64_t version;
    char operation[8];
} Snapshot;

typedef struct {
    char id[FMT_MAX_ID + 1];
    char name[FMT_MAX_ID + 1];
    char columns[FMT_MAX_COLS][FMT_MAX_COL_NAME + 1];
    size_t ncols;
    int64_t *cells;
    size_t nrows;
    size_t rowcap;
    int64_t version;
    Snapshot *snapshots;
    size_t nsnapshots;
    size_t snapcap;
} Dataset;

typedef struct {
    Dataset *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Registry registry;
} Engine;

typedef struct {
    char id[FMT_MAX_ID + 1];
    int64_t value;
} RankedRow;

StatusCode lex_tokenize(const char *line, ParsedLine *out);
StatusCode lex_require(const Params *params, const char *const *required, size_t nrequired,
                       const char *const *optional, size_t noptional);
StatusCode lex_int(const char *text, int64_t *out);
StatusCode lex_ints(const char *text, size_t width, int64_t *out);
StatusCode lex_csv(const char *text, size_t limit, TokenList *out);
const char *lex_get(const Params *params, const char *key);
bool lex_has(const Params *params, const char *key);

void dom_init(Dataset *dataset);
void dom_free(Dataset *dataset);
StatusCode dom_build(Dataset *dataset, const char *id, const char *name,
                     const TokenList *columns);
StatusCode dom_append(Dataset *dataset, const int64_t *values, size_t width);
void dom_replace(Dataset *dataset, int64_t *cells, size_t nrows);
StatusCode dom_copy_cells(const Dataset *dataset, int64_t **out, size_t *nrows);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
Dataset *reg_find(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, Dataset *dataset);
Dataset *reg_at(Registry *registry, size_t index);
size_t reg_count(const Registry *registry);

StatusCode jrn_record(Dataset *dataset, const char *operation);
StatusCode jrn_rollback(Dataset *dataset, int64_t steps, int64_t *version);

StatusCode srch_filter(const Dataset *dataset, size_t column, int64_t low, int64_t high,
                       int64_t **out, size_t *nrows);
StatusCode srch_dedupe(const Dataset *dataset, int64_t **out, size_t *nrows);
StatusCode srch_sort(const Dataset *dataset, size_t column, int64_t **out, size_t *nrows);
StatusCode srch_reverse(const Dataset *dataset, int64_t **out, size_t *nrows);
size_t srch_unique(const Dataset *dataset);
int64_t srch_value(const Dataset *dataset, const char *metric);
StatusCode srch_rank(const Registry *registry, const char *metric, int64_t top,
                     RankedRow **out, size_t *count);

int64_t met_floor_div(int64_t numerator, int64_t denominator);
int64_t met_median(int64_t *values, size_t count);
void met_column(const int64_t *values, size_t count, int64_t *total, int64_t *low,
                int64_t *high, int64_t *middle);
StatusCode met_report(const Dataset *dataset);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
StatusCode ops_define(Engine *engine, const Params *params);
StatusCode ops_append(Engine *engine, const Params *params);
StatusCode ops_filter(Engine *engine, const Params *params);
StatusCode ops_format(Engine *engine, const Params *params);
StatusCode ops_rollback(Engine *engine, const Params *params);
StatusCode ops_report(Engine *engine, const Params *params);
StatusCode ops_leaderboard(Engine *engine, const Params *params);
#endif
