#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 6
#define LEX_TOKEN_LEN 32
#define DOM_MAX_CELLS 100
#define JRN_LIMIT 256
#define SRCH_MAX_LINES 6
#define SRCH_LINE_LEN 160
#define MET_REPORT_LEN 512

typedef long long i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BOUNDS,
    ST_NOT_ADJACENT,
    ST_SAME_CELL,
    ST_STATE,
    ST_NO_MATCH,
    ST_NO_HISTORY,
    ST_CMD,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    int count;
    char items[LEX_MAX_TOKENS][LEX_TOKEN_LEN];
} TokenList;

typedef struct {
    int width;
    int height;
    int colors;
    i64 seed;
    i64 rng;
    int *board;
    i64 score;
    int moves;
    i64 total_cleared;
    int max_cascade;
    i64 *gains;
    size_t gains_len;
    size_t gains_cap;
    i64 *cleared;
} GameState;

typedef struct {
    int count;
    GameState entries[JRN_LIMIT];
} Journal;

typedef struct {
    GameState *state;
} Registry;

typedef struct {
    StatusCode status;
    i64 cleared;
    int cascades;
    i64 gain;
} SwapOutcome;

void lex_tokenize(const char *line, TokenList *list);
StatusCode lex_decode_int(const char *text, i64 *out);
StatusCode lex_require_range(i64 value, i64 low, i64 high);
StatusCode lex_parse_exact(const TokenList *list, int count, i64 low, i64 high,
                           i64 *out);
const char *lex_status_text(StatusCode status);

i64 dom_next_rand(i64 rng);
i64 dom_level(i64 score);
StatusCode dom_state_new(GameState *state, int width, int height, int colors, i64 seed);
StatusCode dom_clone(GameState *target, const GameState *source);
void dom_free(GameState *state);
int dom_find_matches(const GameState *state, int *marked);
bool dom_valid_color(int value, int colors);

void reg_init(Registry *reg, GameState *state);
int reg_cell(const Registry *reg, int x, int y);
i64 reg_count_color(const Registry *reg, int color);
i64 reg_cells(const Registry *reg);
i64 reg_basis_points(const Registry *reg, i64 count);
i64 reg_cleared(const Registry *reg, int color);

StatusCode ops_initial_state(GameState *state, int width, int height, int colors, i64 seed);
void ops_refill(GameState *state);
i64 ops_resolve(GameState *state, int *cascades, i64 *gain);
SwapOutcome ops_attempt_swap(GameState *state, const i64 *coords, Journal *journal);
StatusCode ops_undo(GameState *state, Journal *journal);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
StatusCode jrn_push(Journal *journal, const GameState *snapshot);
StatusCode jrn_pop(Journal *journal, GameState *restored);
int jrn_depth(const Journal *journal);

StatusCode srch_filter(const GameState *state, int color, char *out, size_t cap);
StatusCode srch_cell(const GameState *state, i64 x, i64 y, char *out, size_t cap);
int srch_rank(const GameState *state, int limit,
              char out[SRCH_MAX_LINES][SRCH_LINE_LEN]);

i64 met_mean(const i64 *values, size_t count);
i64 met_median(const i64 *values, size_t count);
void met_leading_color(const GameState *state, int *color, i64 *cleared);
void met_report(const GameState *state, char *out, size_t cap);
