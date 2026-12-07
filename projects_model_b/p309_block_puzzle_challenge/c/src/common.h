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
#include <stdarg.h>
#include <errno.h>

#define BOARD_SIZE 8
#define MAX_RUNS 128
#define MAX_ARGS 12
#define MAX_LINES 140
#define LINE_CAP 512
#define MAX_SNAPS 80

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_BAD_SYNTAX,
    ST_BAD_VALUE,
    ST_NO_ACTIVE,
    ST_GAME_OVER,
    ST_BOUNDS,
    ST_OCCUPIED,
    ST_UNKNOWN_COMMAND
} StatusCode;

typedef struct {
    char keys[MAX_ARGS][32];
    char values[MAX_ARGS][64];
    int count;
} Args;

typedef struct {
    char text[MAX_LINES][LINE_CAP];
    int count;
} Lines;

typedef struct {
    int dr;
    int dc;
} Cell;

typedef struct {
    char id;
    Cell cells[4];
    int count;
} Shape;

typedef struct {
    int64_t id;
    int64_t level;
    int64_t target;
    int64_t score;
    int64_t lines;
    int64_t moves;
    int64_t combo;
    char status[16];
    char hand[3];
    int64_t next_index;
    int board[BOARD_SIZE][BOARD_SIZE];
} Run;

typedef struct {
    Run runs[MAX_RUNS];
    int count;
    int64_t active_id;
    int64_t next_id;
} Registry;

typedef struct {
    int64_t run_id;
    int board[BOARD_SIZE][BOARD_SIZE];
    int64_t score;
    int64_t lines;
    int64_t moves;
    int64_t combo;
    char status[16];
    char hand[3];
    int64_t next_index;
} Snapshot;

typedef struct {
    Snapshot items[MAX_SNAPS];
    int depth;
} Journal;

const char *st_code(StatusCode status);
void lines_reset(Lines *lines);
void lines_add(Lines *lines, const char *format, ...);

int lex_line(char *raw, char *command, Args *args, StatusCode *status);
const char *arg_get(const Args *args, const char *key);
StatusCode lex_ensure_keys(const Args *args, const char *const *allowed, int count);
StatusCode lex_int(const Args *args, const char *key, bool required, int64_t fallback,
                   int64_t low, int64_t high, int64_t *value, bool *present);
StatusCode lex_enum(const Args *args, const char *key, const char *const *choices,
                    int count, bool required, char *value);

void dom_make_run(Run *run, int64_t id, int64_t level, int64_t target);
const Shape *dom_shape(char id);
bool dom_fits(const Run *run, const Shape *shape, int row, int col);
bool dom_any_placement(const Run *run);
int dom_clear_lines(Run *run);
void dom_advance_hand(Run *run, int slot);

void reg_init(Registry *registry);
Run *reg_create(Registry *registry, int64_t level, int64_t target);
Run *reg_get(Registry *registry, int64_t id);
Run *reg_active(Registry *registry);
int64_t reg_abandon_active(Registry *registry);
int reg_total(const Registry *registry);
int reg_status_count(const Registry *registry, const char *status);
Run *reg_at(Registry *registry, int index);

void jrn_init(Journal *journal);
void jrn_reset(Journal *journal);
void jrn_capture(Journal *journal, const Run *run);
int jrn_rollback(Journal *journal, Run *run, int count);
int jrn_depth(const Journal *journal);

StatusCode ops_init(Registry *registry, Journal *journal, const Args *args, Lines *lines);
StatusCode ops_place(Registry *registry, Journal *journal, const Args *args, Lines *lines);
StatusCode ops_undo(Registry *registry, Journal *journal, const Args *args, Lines *lines);

StatusCode srch_query(Registry *registry, const Args *args, Lines *lines);
int srch_leaderboard(Registry *registry, bool has_level, int64_t level, int limit,
                     Run **output, int capacity);

StatusCode met_stats(Registry *registry, const Args *args, Lines *lines);
void met_render_state(const Run *run, Lines *lines);

#endif
