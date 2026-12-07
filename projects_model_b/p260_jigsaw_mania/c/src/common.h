#ifndef JIGSAW_COMMON_H
#define JIGSAW_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_BOARDS 256
#define MAX_TOKENS 32
#define MAX_ID 24
#define MAX_LINE 8192

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
    ST_SYNTAX, ST_RANGE, ST_DUPLICATE, ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    int difficulty;
    int64_t pieces, placed, moves, elapsed, hints;
} Board;

typedef struct {
    Board boards[MAX_BOARDS];
    int count;
} Registry;

typedef struct {
    Registry *snapshots;
    size_t depth;
    size_t capacity;
} Journal;

typedef enum { UF_PLACED = 0, UF_MOVES, UF_ELAPSED, UF_HINTS } UpdateField;

typedef struct {
    UpdateField field;
    int64_t value;
} UpdatePair;

typedef struct {
    UpdatePair pairs[4];
    int count;
} UpdateSpec;

typedef struct {
    int has_difficulty;
    int difficulty;
    int has_status;
    int status;
    int has_min;
    int64_t min_pieces;
    int has_max;
    int64_t max_pieces;
} FilterSpec;

int lex_split(char *line, char *tokens[], int cap);
void lex_upper(char *text);
int lex_equal_ci(const char *left, const char *right);
StatusCode lex_parse_id(const char *text, char out[MAX_ID + 1]);
StatusCode lex_parse_u64(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_update(char *tokens[], int count, UpdateSpec *out);
StatusCode lex_decode_filter(char *tokens[], int count, FilterSpec *out);
StatusCode lex_decode_top(char *tokens[], int count, int64_t *out);
const char *lex_status_name(StatusCode code);

StatusCode dom_make(const char *id, int difficulty, int64_t pieces, Board *out);
int dom_is_complete(const Board *board);
const char *dom_status(const Board *board);
int64_t dom_score(const Board *board);
int64_t dom_progress(const Board *board);

void reg_init(Registry *reg);
Board *reg_get(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Board *board);
StatusCode reg_remove(Registry *reg, const char *id);
int reg_count(const Registry *reg);
int reg_collect_sorted(Registry *reg, Board *out[], int cap);
void reg_copy(Registry *dst, const Registry *src);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *reg);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps);

StatusCode ops_register(Registry *reg, Journal *journal, const char *id, int difficulty, int64_t pieces);
StatusCode ops_update(Registry *reg, Journal *journal, const char *id, const UpdateSpec *spec, int *completed_now);
StatusCode ops_remove(Registry *reg, Journal *journal, const char *id);
StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t steps);

int srch_filter(Registry *reg, const FilterSpec *filter, Board *out[], int cap);
int srch_leaderboard(Registry *reg, int64_t top, Board *out[], int cap);

void met_render_board(const Board *board, char *buf, size_t size);
void met_error(StatusCode code);
void met_filter(Board *boards[], int count);
void met_leaderboard(Board *boards[], int count);

#endif
