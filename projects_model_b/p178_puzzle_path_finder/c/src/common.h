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

#define MAX_TOKENS 16
#define TOKEN_MAX 256
#define KEY_MAX 64
#define ID_MAX 16
#define LINE_MAX_LEN 8192
#define INT_LIMIT 1000000
#define MIN_SIZE 2
#define MAX_SIZE 16
#define MAX_ARROWS 64
#define MAX_DEPTH 64
#define OUT_MAX 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_MISSING_ARG,
    ST_BAD_TYPE,
    ST_RANGE,
    ST_BAD_ID,
    ST_DUP_ID,
    ST_NOT_FOUND,
    ST_NO_LEVEL,
    ST_BAD_CELL,
    ST_OCCUPIED,
    ST_FULL,
    ST_STATE,
    ST_EMPTY,
    ST_UNKNOWN_CMD
} StatusCode;

typedef enum { DIR_U = 0, DIR_R = 1, DIR_D = 2, DIR_L = 3 } Direction;
typedef enum { RUN_RUNNING = 0, RUN_COMPLETE, RUN_STUCK } RunStatus;

typedef struct {
    char key[KEY_MAX];
    char val[TOKEN_MAX];
} Pair;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_MAX];
    int count;
} LexLine;

typedef struct {
    char ident[ID_MAX + 1];
    int x;
    int y;
    int dir;
} Arrow;

typedef struct {
    bool active;
    int size;
    int start_x;
    int start_y;
    int goal_x;
    int goal_y;
    int pos_x;
    int pos_y;
    int ticks;
    int steps;
    RunStatus status;
    Arrow arrows[MAX_ARROWS];
    int arrow_count;
    bool walls[MAX_SIZE][MAX_SIZE];
    int wall_count;
} Registry;

typedef struct {
    bool active;
    int size;
    int start_x;
    int start_y;
    int goal_x;
    int goal_y;
    int pos_x;
    int pos_y;
    int ticks;
    int steps;
    RunStatus status;
    Arrow arrows[MAX_ARROWS];
    int arrow_count;
    bool walls[MAX_SIZE][MAX_SIZE];
    int wall_count;
} Snapshot;

typedef struct {
    Snapshot entries[MAX_DEPTH];
    int depth;
} Journal;

void lex_tokenize(const char *line, LexLine *out);
bool lex_is_comment(const LexLine *line);
int lex_split_pairs(const LexLine *line, Pair *pairs, int *npairs,
                    char *command, size_t command_size);
int lex_decode_int(const char *raw, long long *value);
int lex_decode_ident(const char *raw, char *out, size_t out_size);
int lex_decode_cell(const char *raw, int *x, int *y);
const char *lex_lookup(const Pair *pairs, int npairs, const char *key);
bool lex_reject_unknown(const Pair *pairs, int npairs,
                        const char *const *allowed, int allowed_count);

int dom_dir_index(const char *raw);
const char *dom_dir_name(int index);
int dom_rotate_index(int index, int steps);
bool dom_valid_cell(int size, int x, int y);
int dom_manhattan(int ax, int ay, int bx, int by);
const char *dom_status_name(RunStatus status);
void dom_arrow_delta(int dir, int *dx, int *dy);

void reg_reset(Registry *reg, int size, int sx, int sy, int gx, int gy);
bool reg_in_bounds(const Registry *reg, int x, int y);
Arrow *reg_arrow_at(Registry *reg, int x, int y);
Arrow *reg_find_arrow(Registry *reg, const char *ident);
int reg_add_arrow(Registry *reg, const char *ident, int x, int y, int dir);
int reg_remove_arrow(Registry *reg, const char *ident);
void reg_capture(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);
void reg_sort_ids(Registry *reg, Arrow *out);

StatusCode ops_init(Registry *reg, const Pair *pairs, int npairs,
                    char *out, size_t out_size);
StatusCode ops_wall(Registry *reg, const Pair *pairs, int npairs,
                    char *out, size_t out_size);
StatusCode ops_place(Registry *reg, const Pair *pairs, int npairs,
                     char *out, size_t out_size);
StatusCode ops_rotate(Registry *reg, const Pair *pairs, int npairs,
                      char *out, size_t out_size);
StatusCode ops_step(Registry *reg, const Pair *pairs, int npairs,
                    char *out, size_t out_size);
StatusCode ops_remove(Registry *reg, const Pair *pairs, int npairs,
                      char *out, size_t out_size);
StatusCode ops_undo(Registry *reg, Journal *journal, const Pair *pairs,
                    int npairs, char *out, size_t out_size);

void jrn_clear(Journal *journal);
void jrn_push(Journal *journal, const Snapshot *snap);
int jrn_pop(Journal *journal, Snapshot *snap);
int jrn_replay(Journal *journal, int steps, Snapshot *restored);

StatusCode srch_query(Registry *reg, const Pair *pairs, int npairs,
                      char out[][OUT_MAX], int *out_count, int max_lines);
StatusCode srch_rank(Registry *reg, const Pair *pairs, int npairs,
                     char out[][OUT_MAX], int *out_count, int max_lines);
int srch_distances(const Registry *reg, int *vals);
void srch_histogram(const Registry *reg, int hist[4]);

void met_stats(const Registry *reg, char *out, size_t out_size);
void met_eval(const Registry *reg, char *out, size_t out_size);
void met_state(const Registry *reg, char *out, size_t out_size);
const char *met_grade(int score);

#endif
