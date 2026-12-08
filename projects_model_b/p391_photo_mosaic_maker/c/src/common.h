#ifndef P391_PHOTO_MOSAIC_COMMON_H
#define P391_PHOTO_MOSAIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_IDENT 16
#define MAX_TOKENS 12
#define MAX_TILES 512
#define MAX_MOSAICS 128
#define MAX_CELLS 4096
#define MAX_STOCK 900000
#define MAX_DELTA 765
#define MAX_TOP 50
#define MAX_ROLLBACK 1000
#define MAX_SIDE 64
#define SLOT (MAX_IDENT + 1)
#define LINE_CAP 256

#define MODE_LUMA 0
#define MODE_RGB 1
#define MODE_MIX 2

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_NO_STOCK,
    ST_NO_CELL
} StatusCode;

typedef struct {
    int r;
    int g;
    int b;
} RGB;

typedef struct {
    char tid[MAX_IDENT + 1];
    int r;
    int g;
    int b;
    int64_t stock;
} Tile;

typedef struct {
    char mid[MAX_IDENT + 1];
    int cols;
    int rows;
    int mode;
    char *cells; /* flat buffer of SLOT bytes per cell */
} Mosaic;

typedef struct {
    Tile tiles[MAX_TILES];
    int tile_count;
    Mosaic mosaics[MAX_MOSAICS];
    int mosaic_count;
} Registry;

typedef struct {
    int cell;
    char prev[MAX_IDENT + 1];
    char next[MAX_IDENT + 1];
} JournalEntry;

typedef struct {
    char mid[MAX_IDENT + 1];
    JournalEntry *entries;
    size_t len;
    size_t cap;
} JournalStack;

typedef struct {
    JournalStack stacks[MAX_MOSAICS];
    int count;
} JournalLog;

typedef struct {
    Registry *reg;
    JournalLog *journal;
} Ops;

typedef struct {
    bool ok;
    const char *error;
    int bounds[6];
    int top;
} WindowSpec;

typedef struct {
    int dist;
    const char *tid;
    int64_t stock;
} Hit;

typedef struct {
    char mid[MAX_IDENT + 1];
    int64_t cells;
    int64_t filled;
    int64_t coverage;
    int64_t mean;
    int64_t p50;
    int64_t p90;
    int64_t score;
    int mode;
} Report;

typedef enum {
    CMD_TILE = 0,
    CMD_MOSAIC,
    CMD_PLACE,
    CMD_CLEAR,
    CMD_FILTER,
    CMD_REPORT,
    CMD_ROLLBACK,
    CMD_EXIT,
    CMD_UNKNOWN
} CommandKind;

/* lexer */
int lex_tokenize(char *line, char *tokens[], int max_tokens);
bool lex_ident(const char *token);
bool lex_uint(const char *token, int64_t *out);
bool lex_bounded(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_colour(const char *token, int *out);
bool lex_mode(const char *token, int *out);
bool lex_tile_args(char *const *args, int nargs, int *r, int *g, int *b,
                   int64_t *stock);
WindowSpec lex_window(char *const *args, int nargs);
bool lex_rollback_args(char *const *args, int nargs, int64_t *k);

/* domain */
const char *dom_mode_name(int mode);
RGB dom_target(int cols, int rows, int index);
int dom_luma(RGB colour);
int dom_delta(RGB target, RGB colour);
int dom_fit(int mode, RGB target, RGB colour);
bool dom_valid_grid(int cols, int rows);

/* registry */
void reg_init(Registry *reg);
void reg_destroy(Registry *reg);
Tile *reg_tile(Registry *reg, const char *tid);
const Tile *reg_tile_const(const Registry *reg, const char *tid);
Mosaic *reg_mosaic(Registry *reg, const char *mid);
Tile *reg_put_tile(Registry *reg, const char *tid, int r, int g, int b,
                   int64_t stock);
Mosaic *reg_add_mosaic(Registry *reg, const char *mid, int cols, int rows,
                       int mode);
int reg_filled(const Mosaic *mosaic);
int reg_tile_ids(const Registry *reg, const Tile **out, int cap);
int64_t reg_total_tiles(const Registry *reg);
int64_t reg_total_stock(const Registry *reg);
char *reg_slot(const Mosaic *mosaic, int cell);

/* journal */
void jrn_init(JournalLog *log);
void jrn_free(JournalLog *log);
void jrn_record(JournalLog *log, const char *mid, int cell, const char *prev,
                const char *next);
size_t jrn_depth(const JournalLog *log, const char *mid);
int jrn_rollback(JournalLog *log, Registry *reg, const char *mid, int64_t k);
bool jrn_erase(JournalLog *log, const char *mid);

/* ops */
void ops_init(Ops *ops, Registry *reg, JournalLog *journal);
void ops_register_tile(Ops *ops, char *const *tok, int ntok, char *out,
                       size_t cap);
void ops_create_mosaic(Ops *ops, char *const *tok, int ntok, char *out,
                       size_t cap);
void ops_place(Ops *ops, char *const *tok, int ntok, char *out, size_t cap);
void ops_clear(Ops *ops, char *const *tok, int ntok, char *out, size_t cap);
void ops_rollback(Ops *ops, char *const *tok, int ntok, char *out, size_t cap);

/* search */
int srch_filter(const Registry *reg, const int bounds[6], int top, Hit *hits,
                int cap);

/* metrics */
void met_report(const Registry *reg, const Mosaic *mosaic, Report *out);
void met_format_report(const Report *report, char *out, size_t cap);
void met_format_filter_head(int count, int64_t total_tiles, char *out,
                            size_t cap);
void met_format_hit(const Hit *hit, char *out, size_t cap);

#endif
