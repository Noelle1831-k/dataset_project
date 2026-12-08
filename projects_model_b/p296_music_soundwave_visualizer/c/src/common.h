#ifndef P296_COMMON_H
#define P296_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

typedef int64_t i64;
typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_DEPTH
} StatusCode;

#define LEX_MAX_TOKENS 32
#define LEX_MAX_TOKEN 64
#define LEX_MAX_KV 32

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_MAX_TOKEN + 1];
    int count;
} TokenList;

typedef struct {
    char keys[LEX_MAX_KV][24];
    char values[LEX_MAX_KV][LEX_MAX_TOKEN + 1];
    int count;
} KvList;

typedef struct {
    char id[17];
    i64 bpm;
    i64 duration;
    char style[16];
    char color[16];
    i64 zoom;
} Track;

typedef struct {
    char id[17];
    i64 bpm;
    i64 duration;
    char style[16];
    char color[16];
    i64 zoom;
    i64 score;
    i64 peak;
    i64 energy;
    i64 complexity;
    char band[8];
    i64 low;
    i64 mid;
    i64 high;
} Visual;

typedef struct {
    Track *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Registry state;
} Snapshot;

typedef struct {
    Snapshot *items;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    char field[24];
    char op[4];
    char sort[24];
    char order[8];
    char text[LEX_MAX_TOKEN + 1];
    i64 value;
    i64 limit;
} Query;

StatusCode lex_split_line(const char *line, TokenList *out);
StatusCode lex_int(const char *text, i64 low, i64 high, i64 *out);
StatusCode lex_parse_kv_list(const TokenList *tokens, int start, KvList *out);
int lex_kv_index(const KvList *values, const char *key);
StatusCode lex_predicate(const char *token, char *field, size_t field_size,
                         char *op, size_t op_size, char *value,
                         size_t value_size);
bool lex_valid_id(const char *track_id);
void lex_upper(const char *source, char *out, size_t out_size);

i64 dom_checksum(const char *track_id);
StatusCode dom_make_track(const char *track_id, i64 bpm, i64 duration,
                          const char *style, const char *color, i64 zoom,
                          Track *out);
void dom_visual(const Track *track, Visual *out);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
const Track *reg_find(const Registry *reg, const char *track_id);
bool reg_add(Registry *reg, const Track *track);
bool reg_put(Registry *reg, const Track *track);
bool reg_remove(Registry *reg, const char *track_id);
size_t reg_count(const Registry *reg);
Track *reg_sorted_alloc(const Registry *reg, size_t *count);
bool reg_snapshot(const Registry *reg, Registry *snapshot);
void reg_restore(Registry *reg, const Registry *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_capture(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, Registry *reg, i64 steps);

StatusCode ops_register(const TokenList *tokens, Registry *reg,
                        Journal *journal, char *out, size_t out_size);
StatusCode ops_update(const TokenList *tokens, Registry *reg,
                      Journal *journal, char *out, size_t out_size);
StatusCode ops_remove(const TokenList *tokens, Registry *reg,
                      Journal *journal, char *out, size_t out_size);
StatusCode ops_rollback(const TokenList *tokens, Registry *reg,
                        Journal *journal, char *out, size_t out_size);

StatusCode srch_parse_query(const TokenList *tokens, int start, Query *out);
StatusCode srch_select(const Registry *reg, const Query *query, Visual **rows,
                       size_t *count);

Visual met_view(const Track *track);
i64 met_mean(const i64 *values, size_t count);
i64 met_median(const i64 *values, size_t count);
i64 met_percentile(const i64 *values, size_t count, i64 percent);
void met_format_row(const Visual *row, char *out, size_t out_size);
void met_format_track(const Visual *row, char *out, size_t out_size);
void met_write_aggregate(const Registry *reg);

#endif
