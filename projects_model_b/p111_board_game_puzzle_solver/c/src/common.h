#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define MAX_ROWS 16
#define MAX_COLS 16
#define MAX_PIECES 1000
#define MAX_SNAPSHOTS 1000
#define MAX_LINE 4096
#define MAX_ARGS 16
#define MAX_KEY 24
#define MAX_VALUE 64
#define MAX_ID 16

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_NO_INIT,
    ST_BOUNDS,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_STATE,
    ST_OCCUPIED,
    ST_BUDGET,
    ST_EMPTY,
    ST_CAPACITY
} StatusCode;

typedef enum { PIECE_STAGED = 0, PIECE_PLAYED = 1 } PieceStatus;
typedef enum { KIND_TILE = 0, KIND_BONUS = 1, KIND_TRAP = 2 } Kind;

typedef struct {
    char id[MAX_ID + 1];
    int x;
    int y;
    int value;
    int cost;
    Kind kind;
    PieceStatus status;
    int played_tick;
} Piece;

typedef struct {
    char command[16];
    int argc;
    char keys[MAX_ARGS][MAX_KEY];
    char values[MAX_ARGS][MAX_VALUE];
} LexLine;

typedef struct {
    int rows;
    int cols;
    int count;
    int occupied;
    Piece items[MAX_PIECES];
    int cell[MAX_ROWS][MAX_COLS];
} Registry;

typedef struct {
    char piece_id[MAX_ID + 1];
    int64_t budget_remaining;
    int64_t score;
    int moves;
} Snapshot;

typedef struct {
    Snapshot frames[MAX_SNAPSHOTS];
    int depth;
    int event_count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    bool initialized;
    int rows;
    int cols;
    int64_t budget;
    int64_t remaining;
    int64_t goal;
    int64_t score;
    int moves;
} Engine;

typedef struct {
    int64_t score;
    int64_t coverage_bp;
    int64_t progress_bp;
    int64_t budget_used;
    int moves;
    int goal_met;
} EvalResult;

typedef struct {
    size_t pieces;
    size_t staged;
    size_t played;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t minimum;
    int64_t maximum;
    int64_t score;
    int64_t coverage_bp;
} StatsResult;

typedef enum {
    SORT_ID = 0,
    SORT_X,
    SORT_Y,
    SORT_VALUE,
    SORT_COST,
    SORT_POINTS,
    SORT_STATUS
} SortField;

typedef struct {
    bool kind_any;
    Kind kind;
    bool status_any;
    PieceStatus status;
    int64_t min_value;
    SortField field;
    bool descending;
    int limit;
} QueryOptions;

const char *st_text(StatusCode code);
StatusCode lex_parse(const char *text, LexLine *out, bool *is_blank);
const char *lex_get(const LexLine *line, const char *key);
bool lex_has(const LexLine *line, const char *key);
StatusCode lex_require_exact(const LexLine *line,
                            const char *const *keys, size_t count);
StatusCode lex_reject_args(const LexLine *line);
StatusCode lex_int_arg(const LexLine *line, const char *key,
                       int64_t low, int64_t high, int64_t *out);
bool lex_valid_id(const char *text);
StatusCode lex_id_arg(const LexLine *line, const char *key, const char **out);
StatusCode lex_kind_arg(const LexLine *line, const char *key, Kind *out);

int dom_kind_multiplier(Kind kind);
const char *dom_kind_text(Kind kind);
const char *dom_status_text(PieceStatus status);
int dom_status_code(PieceStatus status);
int64_t dom_points(const Piece *piece);
StatusCode dom_make_piece(const char *id, int x, int y, int value, int cost,
                          Kind kind, Piece *out);
StatusCode dom_check_invariants(const Piece *piece, int rows, int cols);

void reg_reset(Registry *reg, int rows, int cols);
StatusCode reg_add(Registry *reg, const Piece *piece);
Piece *reg_find(Registry *reg, const char *id);
bool reg_cell_owner(const Registry *reg, int x, int y);
StatusCode reg_reserve(Registry *reg, Piece *piece);
void reg_release(Registry *reg, Piece *piece);
size_t reg_status_count(const Registry *reg, PieceStatus status);
size_t reg_played_count(const Registry *reg);

void jrn_reset(Journal *journal);
void jrn_record(Journal *journal, const char *action, const char *piece_id,
                int tick);
StatusCode jrn_push(Journal *journal, const Snapshot *snapshot);
bool jrn_pop(Journal *journal, Snapshot *out);
size_t jrn_depth(const Journal *journal);

StatusCode ops_init(Engine *engine, const LexLine *line, FILE *out);
StatusCode ops_add(Engine *engine, const LexLine *line, FILE *out);
StatusCode ops_play(Engine *engine, const LexLine *line, FILE *out);
StatusCode ops_undo(Engine *engine, const LexLine *line, FILE *out);
StatusCode ops_eval(Engine *engine, const LexLine *line, FILE *out);
StatusCode ops_query(Engine *engine, const LexLine *line, FILE *out);
StatusCode ops_stats(Engine *engine, const LexLine *line, FILE *out);

StatusCode srch_parse_query(const LexLine *line, QueryOptions *options);
size_t srch_run(const Registry *reg, const QueryOptions *options,
                const Piece **selected, size_t capacity);

int64_t met_coverage(size_t played, int64_t cells);
EvalResult met_eval_state(const Engine *engine);
void met_print_eval(const EvalResult *result, FILE *out);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int percentile);
StatsResult met_stats_state(const Engine *engine);
void met_print_stats(const StatsResult *result, FILE *out);

#endif
