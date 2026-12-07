#ifndef SUDOKU_COMMON_H
#define SUDOKU_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SUDOKU_SIZE 9
#define SUDOKU_CELLS 81
#define JOURNAL_MAX 512
#define REQUEST_NAME 16
#define DIFFICULTY_NAME 8
#define LINE_MAX_BYTES 512

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_SYNTAX, ST_UNKNOWN, ST_MISSING,
    ST_SCOPE, ST_FIXED, ST_OCCUPIED, ST_CONFLICT, ST_EMPTY_CELL,
    ST_EMPTY, ST_NO_HINT, ST_FULL
} StatusCode;

typedef struct {
    int row;
    int col;
    int value;
    bool given;
} Cell;

typedef struct {
    char command[REQUEST_NAME];
    int r;
    int c;
    int v;
    int n;
    char difficulty[DIFFICULTY_NAME];
    bool has_difficulty;
    bool has_r;
    bool has_c;
    bool has_v;
    bool has_n;
} Request;

typedef struct {
    int grid[SUDOKU_CELLS];
    bool givens[SUDOKU_CELLS];
    int row_counts[SUDOKU_SIZE][10];
    int col_counts[SUDOKU_SIZE][10];
    int box_counts[SUDOKU_SIZE][10];
} Registry;

typedef struct {
    int grid[SUDOKU_CELLS];
    int moves;
    int hints;
    int undos;
} Snapshot;

typedef struct {
    Snapshot entries[JOURNAL_MAX];
    int size;
} Journal;

typedef struct {
    int row;
    int col;
    int value;
    int candidates;
} Hint;

typedef struct {
    Registry registry;
    Journal journal;
    char difficulty[DIFFICULTY_NAME];
    int moves;
    int hints_count;
    int undos;
} Engine;

const char *status_text(StatusCode code);
const char *difficulty_text(const char *difficulty);
int dom_in_bounds(int row, int col);
int dom_valid_symbol(int value);
void dom_build_cells(const char *difficulty, Cell cells[SUDOKU_CELLS]);
StatusCode lex_parse(const char *line, Request *request);
void reg_load_cells(Registry *registry, const Cell *cells);
void reg_restore_grid(Registry *registry, const int *grid);
void reg_assign(Registry *registry, int row, int col, int value);
void reg_clear_cell(Registry *registry, int row, int col);
int reg_value_at(const Registry *registry, int row, int col);
int reg_is_given(const Registry *registry, int row, int col);
int reg_occupied(const Registry *registry, int row, int col);
int reg_would_conflict(const Registry *registry, int row, int col, int value);
int reg_candidate_values(const Registry *registry, int row, int col, int values[9]);
int reg_filled(const Registry *registry);
int reg_conflict_units(const Registry *registry);
void jrn_record(Journal *journal, const Registry *registry, int moves, int hints, int undos);
int jrn_pop(Journal *journal, Snapshot *snapshot);
void jrn_clear(Journal *journal);
int jrn_size(const Journal *journal);
int srch_total_candidates(const Registry *registry);
int srch_best_hint(const Registry *registry, Hint *hint);
int srch_rank_empty_cells(const Registry *registry, Hint *ranked, int capacity);
int met_progress_percent(int filled);
int met_score(int filled, const char *difficulty, int moves, int hints, int undos, int solved);
void met_format_check(char *out, size_t cap, const char *status, int filled,
                      int errors, int candidates, int score);
void met_format_stats(char *out, size_t cap, const char *difficulty, int filled,
                      int errors, int candidates, int moves, int hints, int undos,
                      int score, int solved);
void ops_engine_init(Engine *engine);
StatusCode ops_init(Engine *engine, const Request *request, char *out, size_t cap);
StatusCode ops_place(Engine *engine, const Request *request, char *out, size_t cap);
StatusCode ops_remove(Engine *engine, const Request *request, char *out, size_t cap);
StatusCode ops_hint(Engine *engine, const Request *request, char *out, size_t cap);
StatusCode ops_undo(Engine *engine, const Request *request, char *out, size_t cap);
StatusCode ops_check(Engine *engine, const Request *request, char *out, size_t cap);
StatusCode ops_stats(Engine *engine, const Request *request, char *out, size_t cap);

#endif
