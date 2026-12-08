#ifndef GRADIENT_COMMON_H
#define GRADIENT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define GM_MAX_ID 12
#define GM_MAX_STOPS 16
#define GM_MAX_ENTITIES 48
#define GM_MAX_FIELDS 8
#define GM_MAX_TOKENS 16
#define GM_MAX_DEPTH 1000
#define GM_OUT_SIZE 8192

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_CMD,
    ST_BAD_ARG,
    ST_BAD_ID,
    ST_BAD_KEY,
    ST_BAD_RANGE,
    ST_BAD_TYPE,
    ST_BAD_COLOR,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_LIMIT,
    ST_EMPTY
} StatusCode;

typedef struct {
    i64 pos;
    i64 r;
    i64 g;
    i64 b;
    i64 alpha;
} Stop;

typedef struct {
    char id[GM_MAX_ID + 1];
    char type[8];
    i64 angle;
    i64 opacity;
    Stop stops[GM_MAX_STOPS];
    int stop_count;
} Gradient;

typedef struct {
    Gradient items[GM_MAX_ENTITIES];
    int count;
} Registry;

typedef struct {
    Registry *states;
    int depth;
    int capacity;
} Journal;

typedef struct {
    char key[24];
    char value[64];
} Field;

typedef struct {
    Field fields[GM_MAX_FIELDS];
    int count;
} FieldMap;

typedef struct {
    char type[8];
    i64 min_stops;
    i64 max_stops;
    i64 min_angle;
    i64 max_angle;
    char sort[8];
    i64 limit;
    char mode[8];
} Query;

const char *status_code(StatusCode code);

int lex_split(char *line, char *keyword, size_t keyword_size, char *tokens[], int max_tokens);
StatusCode lex_fields(char *tokens[], int count, const char *const *allowed, int allowed_count, FieldMap *out);
bool lex_has(const FieldMap *map, const char *key);
const char *lex_get(const FieldMap *map, const char *key);
StatusCode lex_require(const FieldMap *map, const char *const *names, int count);
StatusCode lex_int(const FieldMap *map, const char *key, i64 low, i64 high, i64 *out);
StatusCode lex_id(const FieldMap *map, char *out, size_t size);
StatusCode lex_color(const FieldMap *map, i64 rgb[3]);
StatusCode lex_type(const FieldMap *map, char *out, size_t size);
void lex_lower_copy(char *dst, size_t size, const char *src);

void dom_init(Gradient *gradient, const char *id, const char *type, i64 angle);
Stop *dom_find(Gradient *gradient, i64 pos);
const Stop *dom_find_const(const Gradient *gradient, i64 pos);
bool dom_put_stop(Gradient *gradient, const Stop *stop);
bool dom_drop_stop(Gradient *gradient, i64 pos);
void dom_describe(const Gradient *gradient, char *out, size_t size);
void dom_format_color(const i64 rgb[3], char *out, size_t size);

void reg_init(Registry *registry);
Gradient *reg_get(Registry *registry, const char *id);
const Gradient *reg_get_const(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const Gradient *gradient);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
i64 reg_stop_total(const Registry *registry);
int reg_all(const Registry *registry, const Gradient **rows, int max_rows);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
i64 jrn_rollback(Journal *journal, Registry *registry, i64 steps);
int jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

extern const char *const FILTER_KEYS[];
extern const int FILTER_KEYS_COUNT;

StatusCode srch_parse(const FieldMap *fields, Query *query);
bool srch_match(const Gradient *gradient, const Query *query);
int srch_apply(const Gradient **candidates, int count, const Query *query, const Gradient **rows, int max_rows);

i64 met_mean(const i64 *values, int count);
i64 met_median(const i64 *values, int count);
i64 met_percentile(const i64 *values, int count, i64 pct);
void met_render_rows(const Gradient **rows, int count, char *out, size_t size);
void met_render_stats(const Gradient **rows, int count, char *out, size_t size);

StatusCode ops_define(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size);
StatusCode ops_stop(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size);
StatusCode ops_update(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size);
StatusCode ops_remove(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size);
StatusCode ops_sample(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size);
StatusCode ops_rollback(Registry *registry, Journal *journal, const FieldMap *fields, char *out, size_t size);

#endif /* GRADIENT_COMMON_H */
