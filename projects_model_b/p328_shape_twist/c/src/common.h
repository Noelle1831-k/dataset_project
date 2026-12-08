#ifndef SHAPE_TWIST_COMMON_H
#define SHAPE_TWIST_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ROWS 12
#define MAX_COLS 12
#define MAX_SHAPES 64
#define MAX_CELLS 5
#define MAX_ID 12
#define MAX_ARGS 8
#define LEX_TOKEN_MAX 128
#define MAX_LINE 192
#define MAX_STATE_LINES (MAX_SHAPES + 1)

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[16];
    char value[LEX_TOKEN_MAX];
} Pair;

typedef struct {
    char id[MAX_ID + 1];
    char kind;
    int rot;
    int flip;
    int x;
    int y;
    int n;
    int cells[MAX_CELLS][2];
} Shape;

typedef struct {
    int rows;
    int cols;
    int turn;
    int count;
    int mask[MAX_ROWS][MAX_COLS];
    Shape shapes[MAX_SHAPES];
} State;

typedef struct {
    State *entries;
    int depth;
    int capacity;
} Journal;

typedef struct {
    int initialized;
    State state;
    Journal journal;
} Engine;

int lex_tokenize(const char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens);
int lex_decode_pairs(char tokens[][LEX_TOKEN_MAX], int start, int total,
                     Pair pairs[], int max_pairs);
int lex_parse_int(const char *value, int low, int high, int *out);
StatusCode lex_parse_id(const char *value, char out[MAX_ID + 1]);
const char *lex_get(Pair pairs[], int count, const char *key);
int lex_args_valid(Pair pairs[], int count, int decoded,
                   const char *allowed[], int allowed_count,
                   const char *required[], int required_count);

bool dom_is_kind(char kind);
StatusCode dom_parse_mask(const char *text, int rows, int cols,
                          int mask[MAX_ROWS][MAX_COLS], int *target);
int dom_shape_cells(char kind, int rot, int flip, int x, int y,
                    int cells[MAX_CELLS][2]);
bool dom_cells_in_bounds(const int cells[][2], int n, int rows, int cols);

int reg_find(const State *state, const char *id);
int reg_add(State *state, const Shape *shape);
int reg_remove(State *state, const char *id);
int reg_count(const State *state);
int reg_used_cells(const State *state);
int reg_collides(const State *state, const int cells[][2], int n,
                 const char *ignore_id);
int reg_sorted_shapes(const State *state, Shape out[MAX_SHAPES]);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_free(Journal *journal);
int jrn_record(Journal *journal, const State *state);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, int steps, State *chosen, int *applied);

void ops_init(Engine *engine, int rows, int cols,
              const int mask[MAX_ROWS][MAX_COLS]);
void ops_place(Engine *engine, const char *id, char kind, int rot, int flip,
               int x, int y, char out[MAX_LINE]);
void ops_twist(Engine *engine, const char *id, int has_rot, int rot,
               int has_flip, int flip, char out[MAX_LINE]);
void ops_remove(Engine *engine, const char *id, char out[MAX_LINE]);
void ops_evaluate(const Engine *engine, char out[MAX_LINE]);
void ops_undo(Engine *engine, int steps, char out[MAX_LINE]);
int ops_state(const Engine *engine, char lines[][MAX_LINE], int max_lines);

int srch_find(const Shape shapes[], int count, const char *id);
int srch_collides(const Shape shapes[], int count, const int cells[][2], int n,
                  const char *ignore_id);
int srch_sorted(const Shape shapes[], int count, Shape out[MAX_SHAPES]);
int srch_filter_kind(const Shape shapes[], int count, char kind,
                     Shape out[MAX_SHAPES]);
int srch_used_cells(const Shape shapes[], int count);

void met_evaluate(const State *state, char out[MAX_LINE]);
void met_shape_line(const Shape *shape, char out[MAX_LINE]);
int met_render_state(const State *state, int history,
                     char lines[][MAX_LINE], int max_lines);

#endif
