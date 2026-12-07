#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ASSETS 256
#define MAX_SAMPLES 64
#define MAX_SAMPLE_VALUE 1000
#define MAX_BASE 1000
#define MAX_DIM 4096
#define MIN_DIM 1
#define MAX_STRENGTH 100
#define DEFAULT_STRENGTH 60
#define JOURNAL_LIMIT 16
#define MAX_ID_LEN 24
#define MAX_FIELDS 12
#define MAX_VALUE_LEN 512
#define MAX_COMMAND_LEN 16
#define MAX_LINE_LEN 512
#define MAX_REPLY_LINES 258
#define MAX_ROW_COUNT MAX_ASSETS
#define SHARP_AT 700
#define CLEAR_AT 400
#define SOFT_AT 200
#define MAX_FILTER_BOUND 2000
#define MAX_LIMIT 1000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_NO_SAMPLES,
    ST_NO_HISTORY,
    ST_DUP_ID,
    ST_OUT_OF_RANGE
} StatusCode;

typedef struct {
    int64_t samples[MAX_SAMPLES];
    int count;
} Track;

typedef struct {
    char id[MAX_ID_LEN + 1];
    int64_t width;
    int64_t height;
    int64_t base;
    int64_t intensity;
    Track current;
    Track history[JOURNAL_LIMIT];
    int history_count;
} Asset;

typedef struct {
    Asset items[MAX_ASSETS];
    int count;
} Registry;

typedef struct {
    char command[MAX_COMMAND_LEN];
    char keys[MAX_FIELDS][MAX_ID_LEN + 1];
    char values[MAX_FIELDS][MAX_VALUE_LEN];
    int field_count;
    char error[24];
} ParsedLine;

typedef struct {
    char lines[MAX_REPLY_LINES][MAX_LINE_LEN];
    int line_count;
    bool ok;
    bool stop;
} Reply;

int lex_next_word(const char **cursor, char *word, size_t capacity);
void lex_parse_line(const char *text, ParsedLine *line);
StatusCode lex_parse_int(const char *text, int64_t *out);
StatusCode lex_decode_id(const char *text, char *out);
const char *lex_arg(const ParsedLine *line, const char *key);

int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_div(int64_t numerator, int64_t denominator);
bool dom_between(int64_t value, int64_t low, int64_t high);
const char *dom_verdict(int64_t score);

Asset *reg_create(Registry *reg, const char *id, int64_t width, int64_t height,
                  int64_t base, int64_t intensity);
Asset *reg_find(Registry *reg, const char *id);
int reg_count(const Registry *reg);

int jrn_record(Asset *asset);
int jrn_depth(const Asset *asset);
bool jrn_undo(Asset *asset, int64_t steps);

typedef struct {
    int count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t contrast;
    int64_t score;
} Metrics;

void met_evaluate(const Track *track, int64_t base, int64_t intensity, Metrics *out);
void met_render_metrics(const char *id, const Metrics *metrics, char *out, size_t capacity);
void met_render_row(const Asset *asset, const Metrics *metrics, char *out, size_t capacity);
void met_render_asset(const Asset *asset, int64_t score, const char *verdict,
                      int history, char *out, size_t capacity);

typedef struct {
    int64_t value;
    Asset *asset;
    Metrics stats;
} Row;

int srch_collect(Registry *reg, const char *key, int64_t low, int64_t high, Row *rows);
void srch_order(Row *rows, int count, bool descending);
int srch_top_k(Row *rows, int count, int64_t limit);

void ops_dispatch(Registry *reg, const ParsedLine *line, Reply *reply);
void ops_reset(Reply *reply);
void reply_fail(Reply *reply, const char *code);
void reply_add(Reply *reply, const char *text);

#endif
