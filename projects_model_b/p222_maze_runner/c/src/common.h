#ifndef MAZE_COMMON_H
#define MAZE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEVEL_MIN 1
#define LEVEL_MAX 9
#define SIZE_LOWER 3
#define SIZE_UPPER 21
#define DEFAULT_LEVEL 1
#define DEFAULT_SIZE 9
#define MAX_CELLS 441
#define MAX_STARS 512
#define MAX_EVENTS 4096
#define MAX_TOKENS 20
#define MAX_PAIRS 8
#define KEY_LENGTH 20
#define VALUE_LENGTH 64
#define LINE_LENGTH 1024

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef enum { CELL_OPEN = 0, CELL_WALL = 1, CELL_STAR = 2 } CellKind;

typedef struct {
    int rows;
    int cols;
    unsigned char cells[MAX_CELLS];
} Grid;

typedef struct {
    char key[KEY_LENGTH];
    char value[VALUE_LENGTH];
} KeyValue;

typedef struct {
    KeyValue items[MAX_PAIRS];
    int count;
} KeyValues;

bool lex_is_blank(const char *line);
int lex_tokenize(char *line, char **tokens, int max_tokens);
const char *lex_split_command(char **tokens, int count, char **args,
                              int *arg_count);
bool lex_parse_keyvals(char **args, int arg_count, KeyValues *kv);
bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_parse_choice(const char *raw, const char *const *allowed, int count,
                      const char **out);
bool lex_reject_unknown(const KeyValues *kv, const char *const *allowed,
                        int count);
bool lex_has_key(const KeyValues *kv, const char *key);
const char *lex_get(const KeyValues *kv, const char *key);
bool lex_is_exit_word(const char *word);
bool lex_is_command(const char *word);
void lex_emit_error(const char *code);

bool dom_in_bounds(int rows, int cols, int row, int col);
bool dom_direction(const char *dir, int *dr, int *dc);
bool dom_is_wall_cell(int64_t level, int row, int col);
bool dom_is_star_cell(int64_t level, int row, int col);
void dom_exit_cell(int rows, int cols, int *row, int *col);
int64_t dom_manhattan(int from_row, int from_col, int to_row, int to_col);
Grid dom_build_grid(int level, int rows, int cols);
CellKind dom_cell_at(const Grid *grid, int row, int col);
StatusCode dom_validate_board(int64_t level, int64_t rows, int64_t cols);

typedef struct {
    int row;
    int col;
} StarCell;

typedef struct {
    bool ready;
    int level;
    int rows;
    int cols;
    Grid grid;
    int64_t wall_total;
    int64_t star_total;
    StarCell remaining[MAX_STARS];
    int remaining_count;
    int row;
    int col;
    int64_t steps;
    int64_t stars;
    bool finished;
    int64_t moves;
    int64_t collects;
    int64_t undos;
    int64_t distances[MAX_STARS];
    int distance_count;
} Registry;

void reg_reset(Registry *reg, int level, int rows, int cols);
bool reg_is_wall(const Registry *reg, int row, int col);
bool reg_has_star(const Registry *reg, int row, int col);
bool reg_take_star(Registry *reg, int row, int col);
void reg_put_star(Registry *reg, int row, int col);

typedef enum { EVENT_MOVE = 0, EVENT_COLLECT = 1 } EventKind;

typedef struct {
    EventKind kind;
    int row;
    int col;
    int64_t steps;
    int64_t stars;
    bool finished;
    int64_t distance;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} JournalLog;

void jrn_clear(JournalLog *log);
int jrn_size(const JournalLog *log);
void jrn_record_move(JournalLog *log, int row, int col, int64_t steps,
                     bool finished);
void jrn_record_collect(JournalLog *log, int row, int col, int64_t stars,
                        int64_t distance);
bool jrn_pop_last(JournalLog *log, Event *out);

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

void ops_init(OperationEngine *engine);
StatusCode ops_handle_init(OperationEngine *engine, const KeyValues *kv);
StatusCode ops_handle_move(OperationEngine *engine, const KeyValues *kv);
StatusCode ops_handle_collect(OperationEngine *engine, const KeyValues *kv);
StatusCode ops_handle_undo(OperationEngine *engine, const KeyValues *kv);
void ops_replay(OperationEngine *engine, const Event *entry);

StatusCode srch_handle_query(const Registry *reg, const KeyValues *kv);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int pct);
void met_score(const Registry *reg, int64_t *base, int64_t *bonus,
               int64_t *total);
void met_print_state(const Registry *reg);
void met_print_score(const Registry *reg);
void met_print_stats(const Registry *reg);

#endif
