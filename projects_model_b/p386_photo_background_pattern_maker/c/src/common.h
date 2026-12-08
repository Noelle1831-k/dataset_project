#ifndef P386_COMMON_H
#define P386_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DOM_MAX_ID 12
#define DOM_MAX_STYLE 16
#define DOM_MAX_KIND 12
#define DOM_MAX_SHAPES 50
#define DOM_MAX_COLOR 6
#define LEX_MAX_TOKENS 8
#define LEX_TOKEN_SIZE 64
#define RESULT_MAX_LINES 600
#define RESULT_LINE_SIZE 128
#define JOURNAL_CAPACITY 1200

typedef enum {
    ST_OK = 0,
    ST_BAD_INT,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_DUP_ID,
    ST_LIMIT,
    ST_NO_HISTORY,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char style[DOM_MAX_STYLE];
    int scale;
    int opacity;
    char color[DOM_MAX_COLOR + 1];
} Pattern;

typedef struct {
    char kind[DOM_MAX_KIND];
    int x;
    int y;
    int size;
} Shape;

typedef struct {
    char id[DOM_MAX_ID + 1];
    int width;
    int height;
    int tone;
    bool has_pattern;
    Pattern pattern;
    Shape shapes[DOM_MAX_SHAPES];
    int shape_count;
} Canvas;

typedef struct {
    char token[LEX_MAX_TOKENS][LEX_TOKEN_SIZE];
    int count;
} Tokens;

typedef struct {
    char lines[RESULT_MAX_LINES][RESULT_LINE_SIZE];
    int count;
    bool stop;
} Result;

typedef struct {
    Canvas *items;
    int count;
    int capacity;
} RegistrySnapshot;

typedef struct {
    Canvas *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    RegistrySnapshot *frames;
    int depth;
    int capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

void lex_split(const char *line, Tokens *tokens);
bool lex_decode_id(const char *token, char *out);
bool lex_decode_style(const char *token, char *out);
bool lex_decode_shape(const char *token, char *out);
bool lex_decode_color(const char *token, char *out);
StatusCode lex_parse_int(const char *token, int low, int high, int *out);

int dom_style_bonus(const char *style);
int64_t dom_color_luma(const char *color);
int64_t dom_canvas_score(const Canvas *canvas);
const char *dom_pattern_name(const Canvas *canvas);
void dom_init_canvas(Canvas *canvas, const char *id, int width, int height, int tone);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Canvas *canvas);
Canvas *reg_get(Registry *registry, const char *id);
const Canvas *reg_get_const(const Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_patterned_count(const Registry *registry);
RegistrySnapshot reg_snapshot(const Registry *registry);
void reg_snapshot_free(RegistrySnapshot *snapshot);
void reg_restore(Registry *registry, const RegistrySnapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

int srch_filter(const Registry *registry, int low, int high,
                const Canvas **out, int max_items);
int srch_leaderboard(const Registry *registry, const Canvas **out, int limit);
bool srch_matches_style(const Canvas *canvas, const char *style);

int64_t met_average_score(const Registry *registry);
void met_format_filter(Result *result, const Canvas **matches, int count);
void met_format_report(Result *result, const Registry *registry);
void met_format_inspect(Result *result, const Canvas *canvas);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
void ops_handle(Engine *engine, const Tokens *tokens, Result *result);

#endif
