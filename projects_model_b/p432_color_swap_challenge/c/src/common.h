#ifndef COLOR_SWAP_COMMON_H
#define COLOR_SWAP_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define COLOR_COUNT 6
#define MIN_SIZE 3
#define MAX_SIZE 10
#define MAX_CELLS (MAX_SIZE * MAX_SIZE)
#define MAX_ARGS (MAX_CELLS + 4)
#define INT_LIMIT 1000000
#define MAX_LINE_TOKENS 300
#define MAX_SNAPSHOTS 2000
#define COMMAND_CAP 16
#define INPUT_CAP 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_NO_GAME,
    ST_GAME_OVER,
    ST_NOT_ADJACENT,
    ST_SAME_COLOR,
    ST_NO_MATCH,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    int width;
    int height;
    int cells[MAX_CELLS];
} Board;

typedef struct {
    Board board;
    bool ok;
    StatusCode status;
} BoardBuild;

typedef struct {
    Board board;
    int64_t moves_left;
    int64_t score;
    int64_t cleared;
    int64_t max_chain;
    bool active;
} Snapshot;

typedef struct {
    Board board;
    bool has_board;
    int64_t moves_left;
    int64_t move_limit;
    int64_t target;
    int64_t score;
    int64_t cleared;
    int64_t max_chain;
    bool active;
    int64_t games;
    int64_t attempts;
    int64_t valid;
    int64_t invalid;
    int64_t undos;
} Registry;

typedef struct {
    Snapshot *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    bool blank;
    char command[COMMAND_CAP];
    int64_t args[MAX_ARGS];
    size_t nargs;
    StatusCode status;
} ParsedLine;

typedef struct {
    bool ok;
    StatusCode status;
    int64_t width;
    int64_t height;
    int64_t moves;
    int64_t target;
} StartResult;

typedef struct {
    bool ok;
    StatusCode status;
    int64_t chain;
    int64_t cleared;
    int64_t score;
    int64_t moves;
} SwapResult;

typedef struct {
    bool ok;
    StatusCode status;
    int64_t moves;
    int64_t score;
    int64_t cleared;
} UndoResult;

typedef struct {
    int x;
    int y;
    int color;
} CellPos;

typedef struct {
    int color;
    int64_t count;
} ColorRank;

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

const char *st_code_name(StatusCode status);
void lex_parse_line(const char *line, ParsedLine *out);
int lex_command_arity(const char *command);

void dom_init(Board *board);
BoardBuild dom_build(int width, int height, const int64_t *values, int count);
int dom_get(const Board *board, int x, int y);
void dom_put(Board *board, int x, int y, int value);
void dom_swap(Board *board, int x1, int y1, int x2, int y2);
void dom_match_mask(const Board *board, bool *marked);
bool dom_has_match(const Board *board);
int dom_clear_matches(Board *board);
void dom_apply_gravity(Board *board);

void reg_init(Registry *registry);
bool reg_has_game(const Registry *registry);
void reg_start(Registry *registry, const Board *source, int64_t moves, int64_t target);
bool reg_update_active(Registry *registry);
void reg_complete_swap(Registry *registry, int64_t moves_used);
Snapshot reg_snapshot(const Registry *registry);
void reg_restore(Registry *registry, const Snapshot *snapshot);
int64_t reg_cell_count(const Registry *registry, int color);
int64_t reg_filled_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const Snapshot *snapshot);
bool jrn_restore(Journal *journal, Registry *registry);
void jrn_free(Journal *journal);

void ops_init(Engine *engine, Registry *registry, Journal *journal);
StartResult ops_start(Engine *engine, const int64_t *args, size_t nargs);
SwapResult ops_swap(Engine *engine, int64_t x1, int64_t y1, int64_t x2, int64_t y2);
UndoResult ops_undo(Engine *engine);
bool ops_filter_color(Engine *engine, int64_t color, int *out_color, StatusCode *status);

int srch_filter(const Board *board, int color, CellPos *out, int capacity);
int srch_leaderboard(const Board *board, ColorRank *out, int capacity);
int srch_column_loads(const Board *board, int64_t *out, int capacity);

int64_t met_progress_bps(int64_t cleared, int64_t target);
void met_print_init(const StartResult *result);
void met_print_swap(const SwapResult *result);
void met_print_undo(const UndoResult *result);
void met_print_filter(int color, const CellPos *positions, int count);
void met_print_board(const Registry *registry);
void met_print_stats(const Registry *registry);

#endif
