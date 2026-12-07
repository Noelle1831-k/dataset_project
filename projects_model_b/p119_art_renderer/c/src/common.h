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

#define ID_MAX 16
#define TOKEN_MAX 40
#define MAX_TOKENS 12
#define MAX_LAYERS 128
#define MAX_JOURNAL 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_ID,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_DUP,
    ST_STATE,
    ST_SYNTAX,
    ST_CMD
} StatusCode;

typedef enum {
    FILT_BLUR = 0,
    FILT_SHARPEN,
    FILT_POSTERIZE,
    FILT_GRAIN,
    FILT_EDGE,
    FILT_NONE
} FilterKind;

typedef struct {
    char id[ID_MAX + 1];
    int64_t cols;
    int64_t rows;
    int64_t palette;
    int64_t strokes;
    int64_t intensity;
    int64_t filter_count;
    int64_t filter_total;
    int64_t seq;
    bool live;
} Layer;

typedef struct {
    Layer items[MAX_LAYERS];
    int count;
    int64_t seq;
} Registry;

typedef enum {
    UNDO_CREATE = 0,
    UNDO_STROKE,
    UNDO_FILTER,
    UNDO_REMOVE
} UndoKind;

typedef struct {
    int kind;
    char id[ID_MAX + 1];
    int64_t a;
    int64_t b;
    int64_t c;
    int64_t d;
    int64_t e;
} Undo;

typedef struct {
    Undo items[MAX_JOURNAL];
    int count;
} Journal;

/* lexer.c */
int lex_split(char *line, char *tokens[], int max_tokens);
void lex_upper(char *text);
bool lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_valid_id(const char *token, char *out);
int lex_parse_kind(const char *token);

/* domain.c */
const char *dom_status_code(StatusCode status);
const char *dom_kind_name(int kind);
void dom_layer_init(Layer *layer, const char *id, int64_t cols, int64_t rows,
                    int64_t palette, int64_t seq);
bool dom_is_live(const Layer *layer);
int64_t dom_density(const Layer *layer);
void dom_apply_filter(const Layer *layer, int kind, int64_t amount,
                      int64_t *intensity, int64_t *palette, int64_t *total);

/* registry.c */
void reg_init(Registry *registry);
Layer *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Layer *layer);
bool reg_drop(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_live_count(const Registry *registry);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_record(Journal *journal, int kind, const char *id, const Layer *prev);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Registry *registry, Journal *journal, int64_t steps, int64_t *undone);

/* metrics.c */
int64_t met_score(const Layer *layer);
void met_aggregate(const int64_t *values, int count, int64_t *mean, int64_t *median);
void met_print_layer(const Layer *layer);
void met_print_rank_line(int position, const Layer *layer, int64_t value);
void met_print_rank_footer(int count, int64_t mean, int64_t median);
void met_print_stroke(const char *id, int64_t strokes, int64_t intensity);

/* search.c */
void srch_rank(Registry *registry, int64_t limit);

/* ops.c */
StatusCode ops_create(Registry *registry, Journal *journal, char **tokens, int ntok);
StatusCode ops_stroke(Registry *registry, Journal *journal, char **tokens, int ntok);
StatusCode ops_filter(Registry *registry, Journal *journal, char **tokens, int ntok);
StatusCode ops_remove(Registry *registry, Journal *journal, char **tokens, int ntok);
StatusCode ops_rollback(Registry *registry, Journal *journal, char **tokens, int ntok);

#endif
