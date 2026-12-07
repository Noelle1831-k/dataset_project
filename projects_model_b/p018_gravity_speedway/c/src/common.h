#ifndef GRAVITY_SPEEDWAY_COMMON_H
#define GRAVITY_SPEEDWAY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define MAX_RACERS 128
#define MAX_SNAPSHOTS 64
#define MAX_FIELDS 10
#define MAX_TOKENS 12
#define TOKEN_LEN 64
#define KEY_LEN 12
#define VALUE_LEN 64
#define MAX_OUT_LINES 132
#define OUT_LINE_LEN 240

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_ROLLBACK,
    ST_ENERGY,
    ST_FINISHED,
    ST_CAPACITY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[20];
    char craft[10];
    int64_t accel;
    int64_t handling;
    int64_t distance;
    int64_t energy;
    char status[12];
    int64_t runs;
    int64_t best_gain;
} Racer;

typedef struct {
    Racer racers[MAX_RACERS];
    int count;
    int64_t sequence;
} Registry;

typedef struct {
    Registry snapshots[MAX_SNAPSHOTS];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char keys[MAX_FIELDS][KEY_LEN];
    char values[MAX_FIELDS][VALUE_LEN];
    int count;
} FieldMap;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char lines[MAX_OUT_LINES][OUT_LINE_LEN];
    int count;
} Response;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t minimum;
    int64_t maximum;
    int64_t ready;
    int64_t active;
    int64_t low;
    int64_t finished;
} Metrics;

StatusCode lex_trim(const char *source, char *target, size_t capacity);
StatusCode lex_tokenize(const char *line, TokenList *tokens);
StatusCode lex_decode(const TokenList *tokens, FieldMap *fields);
StatusCode lex_validate(const FieldMap *fields, const char *allowed[], int allowed_count,
                        const char *required[], int required_count);
bool lex_has(const FieldMap *fields, const char *key);
const char *lex_get(const FieldMap *fields, const char *key);
bool lex_parse_int(const char *text, int64_t minimum, int64_t maximum, int64_t *out);
bool lex_choice(const char *value, const char *choices[], int choice_count, char *out);
bool lex_identifier(const char *text);

Racer dom_build(const char *id, const char *craft, int64_t accel, int64_t handling);
int64_t dom_capacity(const Racer *racer);
int64_t dom_gain(const Racer *racer, int64_t throttle, int64_t steer);
int64_t dom_cost(const Racer *racer, int64_t throttle, int64_t steer);
const char *dom_status_for(int64_t distance, int64_t energy);

bool reg_add(Registry *registry, const Racer *racer);
Racer *reg_get(Registry *registry, const char *id);
int reg_count(const Registry *registry);
void reg_restore(Registry *registry, const Registry *snapshot);

void jrn_record(Journal *journal, const Registry *registry);
bool jrn_rollback(Journal *journal, int count, Registry *out);
int jrn_depth(const Journal *journal);

int srch_collect(Registry *registry, const char *craft, const char *status,
                 Racer *out[], int capacity);
void srch_rank(Racer *racers[], int count, int limit, Racer *out[]);
void srch_render(const Racer *racer, char *line, size_t capacity);

void met_summarize(Racer *const racers[], int count, Metrics *metrics);
void met_render(const Metrics *metrics, char *line, size_t capacity);
void resp_add(Response *response, const char *format, ...);

void ops_emit_error(Response *response, StatusCode status);
StatusCode ops_register(Engine *engine, const FieldMap *fields, Response *response);
StatusCode ops_run(Engine *engine, const FieldMap *fields, Response *response);
StatusCode ops_tune(Engine *engine, const FieldMap *fields, Response *response);
StatusCode ops_rollback(Engine *engine, const FieldMap *fields, Response *response);
StatusCode ops_filter(Engine *engine, const FieldMap *fields, Response *response);
StatusCode ops_leaderboard(Engine *engine, const FieldMap *fields, Response *response);

#endif
