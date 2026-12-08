#ifndef TEXTURE_COMMON_H
#define TEXTURE_COMMON_H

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

#define TEX_ID_MAX 24
#define LEX_TOKEN_MAX 40
#define MAX_TOKENS 32
#define MAX_FIELDS 10
#define MAX_TEXTURES 320
#define MAX_JOURNAL 480
#define GRID_SIZE 32
#define HIST_BINS 8
#define HASH_MOD 2147483647LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_BOUNDS,
    ST_DUPLICATE,
    ST_ROLLBACK
} StatusCode;

typedef enum {
    BLEND_NORMAL = 0,
    BLEND_ADD,
    BLEND_MULTIPLY,
    BLEND_OVERLAY,
    BLEND_COUNT
} BlendMode;

typedef enum { TILE_CLAMP = 0, TILE_SEAMLESS, TILE_COUNT } TilingMode;

typedef struct {
    char id[TEX_ID_MAX + 1];
    int64_t seed;
    int64_t scale;
    int64_t octaves;
    int64_t contrast;
    BlendMode blend;
    TilingMode tiling;
} Texture;

typedef struct {
    Texture items[MAX_TEXTURES];
    char order[MAX_TEXTURES][TEX_ID_MAX + 1];
    int count;
} RegState;

typedef struct {
    RegState states[MAX_JOURNAL];
    int depth;
} Journal;

typedef struct {
    RegState reg;
    Journal jrn;
} OpsEngine;

typedef struct {
    char key[16];
    char value[LEX_TOKEN_MAX];
} FieldPair;

typedef struct {
    char tokens[MAX_TOKENS][LEX_TOKEN_MAX];
    int count;
} TokenList;

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} OutBuf;

typedef struct {
    bool has_blend;
    BlendMode blend;
    bool has_tiling;
    TilingMode tiling;
    bool has_min;
    int64_t min_contrast;
    bool has_max;
    int64_t max_contrast;
    bool has_limit;
    int64_t limit;
    int sort_kind;
    bool descending;
} Criteria;

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t minimum;
    int64_t maximum;
    int64_t spread;
    int64_t energy;
    int64_t coverage_bp;
    int64_t unique;
    int64_t checksum;
} Metrics;

int lex_tokenize(const char *line, char (*tokens)[LEX_TOKEN_MAX], int cap);
bool lex_is_ident(const char *tok);
bool lex_to_int(const char *text, int64_t *out);
StatusCode lex_parse_pairs(char (*tokens)[LEX_TOKEN_MAX], int ntokens,
                           FieldPair *pairs, int *npairs);
StatusCode lex_check_keys(const char *cmd, const FieldPair *pairs, int npairs);
bool lex_in_bounds(const char *name, int64_t value);
StatusCode lex_decode_int(const char *name, const char *raw, int64_t *out);
StatusCode lex_decode_mode(const char *raw, const char *const *table, int count, int *index);
StatusCode lex_decode_blend(const char *raw, BlendMode *out);
StatusCode lex_decode_tiling(const char *raw, TilingMode *out);
const char *lex_field(const FieldPair *pairs, int npairs, const char *key);

const char *dom_blend_name(BlendMode mode);
const char *dom_tiling_name(TilingMode mode);
const char *dom_sort_name(int kind);
StatusCode dom_build(const char *id, const FieldPair *fields, int npairs, Texture *out);
StatusCode dom_apply(const Texture *base, const FieldPair *fields, int npairs, Texture *out);
StatusCode dom_check(const Texture *tex);
int64_t dom_value_of(const Texture *tex, const char *key);
void dom_render_key(const Texture *tex, char *buf, size_t cap);

void reg_init(RegState *reg);
int reg_count(const RegState *reg);
int reg_find(const RegState *reg, const char *id);
const Texture *reg_get(const RegState *reg, const char *id);
StatusCode reg_add(RegState *reg, const Texture *tex);
StatusCode reg_replace(RegState *reg, const Texture *tex);
StatusCode reg_remove(RegState *reg, const char *id, Texture *out);
int64_t reg_total(const RegState *reg, const char *field);

void jrn_init(Journal *j);
int jrn_depth(const Journal *j);
StatusCode jrn_push(Journal *j, const RegState *reg);
StatusCode jrn_rollback(Journal *j, int64_t steps, RegState *out);

void ops_init(OpsEngine *eng);
StatusCode ops_define(OpsEngine *eng, const FieldPair *fields, int npairs);
StatusCode ops_update(OpsEngine *eng, const FieldPair *fields, int npairs);
StatusCode ops_remove(OpsEngine *eng, const FieldPair *fields, int npairs);
StatusCode ops_rollback(OpsEngine *eng, const FieldPair *fields, int npairs);

StatusCode srch_collect(const FieldPair *fields, int npairs, Criteria *out);
bool srch_matches(const Texture *tex, const Criteria *crit);
void srch_sort(Texture *items, int n, int kind, bool descending);
int srch_select(const RegState *reg, const Criteria *crit, Texture *out, int cap);
int srch_top_k(const RegState *reg, int kind, int64_t k, Texture *out, int cap);

int64_t met_hash(int64_t a, int64_t b, int64_t c);
int64_t met_raw_sample(const Texture *tex, int64_t index);
void met_render_pixels(const Texture *tex, int64_t *pixels);
void met_evaluate(const int64_t *pixels, int n, Metrics *out);
void met_histogram(const int64_t *pixels, int n, int64_t *bins);

void ob_init(OutBuf *buf);
void ob_free(OutBuf *buf);
void ob_append(OutBuf *buf, const char *text);
void ob_appendf(OutBuf *buf, const char *fmt, ...);
void ob_newline(OutBuf *buf);

void met_format_report(const Texture *tex, OutBuf *out);
void met_format_report_all(const RegState *reg, OutBuf *out);
void met_format_filter(const Texture *items, int n, OutBuf *out);
void met_format_leaderboard(const char *key, const Texture *items, int n, OutBuf *out);

const char *sta_code(StatusCode st);
void cli_handle_line(const char *text, OpsEngine *eng, OutBuf *out, bool *stop);
int cli_run(void);

#endif
