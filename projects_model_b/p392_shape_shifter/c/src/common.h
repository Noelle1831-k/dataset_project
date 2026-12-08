#ifndef SHAPE_SHIFTER_COMMON_H
#define SHAPE_SHIFTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ROWS 6
#define MAX_COLS 6
#define MAX_CELLS 36
#define MAX_PIECES 44
#define MAX_HISTORY 32
#define ID_LEN 16
#define KEY_LEN 16
#define VAL_LEN 256
#define MAX_LINE 2048
#define MAX_TOKENS 12
#define EXACT_POINTS 100
#define PARTIAL_POINTS 45

#define SHAPE_EMPTY 0
#define SHAPE_SQUARE 1
#define SHAPE_TRIANGLE 2
#define SHAPE_CIRCLE 3

#define CLASS_EXACT 0
#define CLASS_PARTIAL 1
#define CLASS_MISMATCH 2
#define CLASS_OFF 3

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_NO_PUZZLE,
    ST_BOUNDS,
    ST_COLLISION,
    ST_SHAPE,
    ST_ID,
    ST_PATTERN,
    ST_HISTORY,
    ST_CAPACITY,
    ST_STATUS,
    ST_SORT,
    ST_COMMAND
} StatusCode;

typedef struct {
    char id[ID_LEN];
    int shape;
    int x;
    int y;
    int rot;
} Piece;

typedef struct {
    int rows;
    int cols;
    int slots;
    int slot_shape[MAX_CELLS];
    int slot_rot[MAX_CELLS];
} Puzzle;

typedef struct {
    Piece items[MAX_PIECES];
    int count;
} Registry;

typedef struct {
    Puzzle puzzle;
    Registry registry;
    int initialized;
} GameState;

typedef struct {
    GameState frames[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    GameState state;
    Journal journal;
} Game;

typedef struct {
    char command[KEY_LEN];
    int count;
    char keys[MAX_TOKENS][KEY_LEN];
    char vals[MAX_TOKENS][VAL_LEN];
} LexLine;

typedef struct {
    Piece piece;
    int points;
    int cls;
} FitRecord;

typedef struct {
    const char *state;
    int exact;
    int partial;
    int mismatch;
    int off;
    int slots;
    int pieces;
    int score;
    int fit_bp;
    int mean;
    int median;
    int p90;
    int outliers;
} Summary;

const char *st_text(StatusCode status);
StatusCode lex_parse_line(char *raw, LexLine *out);
const char *lex_get(const LexLine *line, const char *key);
StatusCode lex_check_keys(const LexLine *line, const char *const *required, int nreq,
                          const char *const *optional, int nopt);
StatusCode lex_parse_int(const char *raw, int low, int high, int *out);
StatusCode lex_parse_shape(const char *raw, int *shape);
StatusCode lex_decode_pattern(const char *raw, int rows, int cols, Puzzle *puzzle);

StatusCode dom_puzzle_init(Puzzle *puzzle, int rows, int cols);
int dom_capacity(const Puzzle *puzzle);
bool dom_valid_id(const char *ident);
StatusCode dom_build_piece(const char *ident, int shape, int x, int y, int rot,
                           const Puzzle *puzzle, Piece *out);
void dom_copy_piece(Piece *dest, const Piece *src);
const char *dom_shape_name(int shape);
const char *dom_class_name(int cls);
int dom_fit(const Piece *piece, const Puzzle *puzzle);
const char *dom_state_name(int piece_count, int exact, int slots);

void reg_clear(Registry *registry);
int reg_count(const Registry *registry);
int reg_index(const Registry *registry, const char *ident);
StatusCode reg_add(Registry *registry, const Piece *piece);
StatusCode reg_replace(Registry *registry, const Piece *piece);
StatusCode reg_remove(Registry *registry, const char *ident, Piece *out);
int reg_owner_at(const Registry *registry, int x, int y, const char *ignore);

void jrn_reset(Journal *journal);
void jrn_capture(Journal *journal, const GameState *state);
StatusCode jrn_undo(Journal *journal, int steps, GameState *out);

StatusCode ops_init(Game *game, const Puzzle *puzzle);
StatusCode ops_place(Game *game, const char *ident, int shape, int x, int y, int rot, Piece *out);
StatusCode ops_shift(Game *game, const char *ident, int x, int y, int rot, Piece *out);
StatusCode ops_remove(Game *game, const char *ident, Piece *out);
StatusCode ops_undo(Game *game, int steps);
const char *ops_alert(const Game *game, int fit_bp);

int srch_scan(const GameState *state, FitRecord *records);
int srch_filter(const FitRecord *input, int count, const int *shape, const int *cls,
                FitRecord *output);
void srch_sort(FitRecord *records, int count, int mode);
int srch_top_k(FitRecord *records, int count, int limit);
StatusCode srch_status_code(const char *raw, int *cls);
StatusCode srch_sort_mode(const char *raw, int *mode);

void met_evaluate(const FitRecord *records, int count, int pieces, int slots, Summary *out);
void met_print_score(const Summary *summary, const char *alert);
void met_print_list(const FitRecord *records, int count, int total);

#endif
