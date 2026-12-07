#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 9
#define CELLS 81
#define MAX_HISTORY 20000
#define MAX_TOKENS 8
#define TOKEN_LEN 96

typedef enum {
    ST_OK = 0,
    ST_NO_INIT,
    ST_BAD_ARGS,
    ST_RANGE,
    ST_GIVEN,
    ST_CONFLICT,
    ST_EMPTY,
    ST_COMPLETE,
    ST_NO_SOLUTION,
    ST_BAD_PUZZLE,
    ST_INIT_CONFLICT
} Status;

typedef struct {
    int idx;
    int previous;
    int current;
    int kind;
} Move;

typedef struct {
    int cells[CELLS];
    bool givens[CELLS];
    bool ready;
    int givens_count;
    int moves;
    int invalid;
    int hints;
    int undos;
    int history_count;
    Move history[MAX_HISTORY];
} Board;

typedef struct {
    int code;
    int previous;
} MutationResult;

typedef struct {
    int count;
    int idx;
    int values[9];
} RankedCell;

typedef struct {
    int row;
    int col;
    int symbol;
} Hint;

const char *status_name(Status code);
bool parse_integer(const char *token, int *out);
bool parse_bounded(const char *token, int low, int high, int *out);
bool parse_coord(const char *token, int *out);
bool parse_symbol(const char *token, int *out);
int split_line(char *line, char tokens[][TOKEN_LEN], int max_tokens);
void command_upper(char *text);

Board new_board(void);
void reset_board(Board *board);
int index_of(int row, int col);
int count_conflicts(const int *cells);
Status load_puzzle(Board *board, const char *text);
int filled_count(const Board *board);

void query_init(void);
int candidate_values(const int *cells, int idx, int *values);
bool has_conflict(const int *cells, int idx, int symbol);
int candidate_total(const Board *board);
void check_status(const Board *board, char *buf, size_t cap);
bool is_complete(const Board *board);

void note_invalid(Board *board);
MutationResult set_cell(Board *board, int row, int col, int symbol);
MutationResult clear_cell(Board *board, int row, int col);
MutationResult place_hint(Board *board, int row, int col, int symbol);

void clear_history(Board *board);
void record_move(Board *board, int row, int col, int previous, int current, int kind);
int undo_moves(Board *board, int count);

int ranked_empties(const int *cells, RankedCell *out);
bool solve_cells(const int *cells, int *solved);
bool best_hint(const Board *board, Hint *hint);

int compute_score(const Board *board);
void stats_line(const Board *board, char *buf, size_t cap);

#endif
