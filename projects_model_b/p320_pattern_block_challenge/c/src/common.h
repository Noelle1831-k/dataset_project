#ifndef PATTERN_BLOCK_COMMON_H
#define PATTERN_BLOCK_COMMON_H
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

#define ID_MAX 99999
#define NAME_CAP 16
#define VALUE_CAP 64
#define ARG_CAP 8
#define OUT_CAP 16384

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char code[NAME_CAP];
} Error;

typedef struct {
    char key[NAME_CAP];
    char value[VALUE_CAP];
} Arg;

typedef struct {
    Arg items[ARG_CAP];
    int count;
} Args;

typedef struct {
    char command[NAME_CAP];
    Args args;
} Parsed;

typedef struct {
    int row;
    int col;
} Cell;

typedef struct {
    Cell items[8];
    int count;
} Shape;

typedef struct {
    int id;
    char kind[8];
    int rot;
    int row;
    int col;
    char status[8];
    int area;
} Block;

typedef struct {
    Block *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    int level;
    int rows;
    int cols;
    Block *blocks;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int depth;
    int capacity;
} Journal;

typedef struct Game {
    bool initialized;
    int level;
    int rows;
    int cols;
    Registry registry;
    Journal journal;
} Game;

typedef struct {
    char kind[8];
    char status[8];
    char sort[8];
    int limit;
    int hint;
} ReportQuery;

typedef struct {
    Block *rows;
    int count;
    int hint;
    int empty_row;
    int empty_col;
} QueryResult;

void err_set(Error *err, const char *code);
int lex_parse(const char *line, Parsed *out, Error *err);
bool lex_int(const char *text, int *value, Error *err);
bool lex_need_int(const Args *args, const char *key, int *value, Error *err);
bool lex_opt_int(const Args *args, const char *key, int fallback, int *value, Error *err);
bool lex_text(const Args *args, const char *key, char *out, size_t cap, Error *err);
bool lex_enum(const Args *args, const char *key, const char *const *allowed, int count, char *out, size_t cap, Error *err);
bool lex_no_args(const Args *args, Error *err);
bool lex_args_has(const Args *args, const char *key);
const char *lex_args_get(const Args *args, const char *key);

bool dom_kind_valid(const char *kind);
int dom_kind_area(const char *kind);
int dom_level_rows(int level);
int dom_level_cols(int level);
void dom_rotate(const char *kind, int rot, Shape *shape);
void dom_footprint(const char *kind, int rot, int row, int col, Shape *shape);
bool dom_fit(const Shape *shape, int rows, int cols);
Block dom_make_block(int id, const char *kind, int rot, int row, int col, const char *status);
void dom_first_empty(int rows, int cols, const Registry *registry, int *row, int *col);

void reg_init(Registry *registry);
void reg_clear(Registry *registry);
bool reg_add(Registry *registry, const Block *block);
Block *reg_find(Registry *registry, int id);
int reg_coverage(const Registry *registry);
int reg_placed_count(const Registry *registry);
int reg_removed_count(const Registry *registry);
bool reg_occupied(const Registry *registry, int row, int col, int ignore_id);
bool reg_restore(Registry *registry, const Block *blocks, int count);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
bool jrn_record(Game *game);
bool jrn_undo(Game *game, const Args *args, char *out, size_t cap, Error *err);
void snap_free(Snapshot *snapshot);

bool ops_init(Game *game, const Args *args, char *out, size_t cap, Error *err);
bool ops_place(Game *game, const Args *args, char *out, size_t cap, Error *err);
bool ops_move(Game *game, const Args *args, char *out, size_t cap, Error *err);
bool ops_remove(Game *game, const Args *args, char *out, size_t cap, Error *err);

bool srch_execute(const Game *game, const Args *args, QueryResult *result, Error *err);
void srch_free(QueryResult *result);
int met_scaled_mean(const Block *blocks, int count);
int met_scaled_median(const Block *blocks, int count);
int met_outliers(const Block *blocks, int count, int mean_scaled);
bool met_render(const Game *game, const Block *blocks, int count, int hint, int empty_row, int empty_col, char *out, size_t cap);

#endif
