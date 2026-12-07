#ifndef ANOMALY_COMMON_H
#define ANOMALY_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_CAP 25
#define MODE_CAP 8
#define TOKEN_CAP 64
#define MAX_TOKENS 32
#define MAX_PARAMS 8
#define MAX_LINES 101
#define LINE_CAP 512

typedef long long i64;
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_UNKNOWN, ST_DUPLICATE, ST_NOT_FOUND, ST_EMPTY } StatusCode;
const char *status_code(StatusCode status);

typedef struct {
    char id[ID_CAP];
    char metric[ID_CAP];
    i64 baseline;
    i64 threshold;
    char mode[MODE_CAP];
    i64 *values;
    size_t len;
    size_t cap;
    i64 alerts;
    i64 total;
    i64 low;
    i64 high;
    i64 latest;
    i64 score;
} Series;

typedef struct {
    Series *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Registry *snapshots;
    char (*actions)[16];
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_CAP];
    int count;
} Tokens;

typedef struct {
    char key[32];
    char value[TOKEN_CAP];
} Param;

typedef struct {
    Param items[MAX_PARAMS];
    int count;
} Params;

typedef struct {
    char lines[MAX_LINES][LINE_CAP];
    int count;
} Output;

int lex_tokenize(const char *line, Tokens *tokens);
StatusCode lex_parse_int(const char *token, i64 low, i64 high, i64 *out);
bool lex_valid_name(const char *token);
StatusCode lex_collect(const Tokens *tokens, Params *params);
const char *lex_param(const Params *params, const char *key);
void out_push(Output *output, const char *line);

StatusCode dom_make(Series *series, const char *id, const char *metric, i64 baseline, i64 threshold, const char *mode);
StatusCode dom_parse_mode(const char *token, char *mode);
i64 dom_deviation(i64 value, i64 baseline, const char *mode);
i64 dom_score(i64 value, i64 baseline, i64 threshold, const char *mode);
const char *dom_status(i64 score);
StatusCode dom_absorb(Series *series, i64 value, i64 *score);
StatusCode dom_clone(Series *dst, const Series *src);
void dom_clear(Series *series);

void reg_init(Registry *registry);
void reg_clear(Registry *registry);
StatusCode reg_add(Registry *registry, const Series *series);
Series *reg_get(Registry *registry, const char *id);
StatusCode reg_remove(Registry *registry, const char *id);
size_t reg_size(const Registry *registry);
i64 reg_metric_count(const Registry *registry, const char *metric);
StatusCode reg_clone(const Registry *source, Registry *target);
void reg_restore(Registry *registry, const Registry *snapshot);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry, const char *action);
size_t jrn_depth(const Journal *journal);
const char *jrn_last_action(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, i64 steps, i64 *remaining);

StatusCode ops_register(Engine *engine, const Tokens *tokens, Output *output);
StatusCode ops_sample(Engine *engine, const Tokens *tokens, Output *output);
StatusCode ops_update(Engine *engine, const Tokens *tokens, Output *output);
StatusCode ops_remove(Engine *engine, const Tokens *tokens, Output *output);
StatusCode ops_rollback(Engine *engine, const Tokens *tokens, Output *output);

StatusCode srch_filter(Registry *registry, const Tokens *tokens, Output *output);
StatusCode met_report(Registry *registry, const Tokens *tokens, Output *output);
i64 met_signed_divide(i64 total, i64 count);

#endif
