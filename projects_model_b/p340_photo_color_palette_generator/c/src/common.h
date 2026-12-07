#ifndef PALETTE_COMMON_H
#define PALETTE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PHOTOS 128
#define MAX_COLORS 128
#define MAX_JOURNAL 1024
#define MAX_ARGS 8
#define LINE_CAP 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_LIMIT,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char hex[7];
    int64_t count;
} Color;

typedef struct {
    char id[17];
    char name[33];
    Color colors[MAX_COLORS];
    int ncolors;
    int64_t total;
    bool active;
} Photo;

typedef struct {
    Photo photos[MAX_PHOTOS];
    int used;
} Registry;

typedef struct {
    char id[17];
    Photo snapshot;
    bool has_snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char verb[16];
    char keys[MAX_ARGS][16];
    char values[MAX_ARGS][64];
    int nargs;
} Command;

typedef struct {
    char hex[7];
    int64_t count;
    int lum;
    int hue;
} ColorRow;

typedef struct {
    ColorRow rows[MAX_COLORS];
    int matched;
    int shown;
} FilterResult;

typedef struct {
    char id[17];
    char name[33];
    int64_t unique;
    int64_t total;
    int64_t score;
} RankRow;

StatusCode lex_parse(Command *cmd, const char *line);
const char *lex_arg(const Command *cmd, const char *key);
StatusCode lex_arg_text(const Command *cmd, const char *key, char *out, size_t cap);
StatusCode lex_arg_int(const Command *cmd, const char *key, int64_t low,
                       int64_t high, bool has_default, int64_t fallback,
                       int64_t *out);
StatusCode lex_parse_hex(const char *raw, char out[7]);
bool lex_valid_id(const char *value);
bool lex_valid_name(const char *value);
StatusCode lex_hex_rgb(const char *code, int *r, int *g, int *b);
const char *lex_status_name(StatusCode status);

void dom_init_photo(Photo *photo, const char *id, const char *name);
void dom_clone(Photo *dst, const Photo *src);
int dom_color_index(const Photo *photo, const char *code);
void dom_add_samples(Photo *photo, const char *code, int64_t amount);
int64_t dom_luminance(const char *code);
int dom_hue(const char *code);
void dom_complement(const char *code, char out[7]);
bool dom_valid_mode(const char *mode);

void reg_init(Registry *reg);
Photo *reg_find(Registry *reg, const char *id);
StatusCode reg_require(Registry *reg, const char *id, Photo **out);
StatusCode reg_put(Registry *reg, const Photo *photo);
void reg_remove(Registry *reg, const char *id);
int reg_size(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *id, const Photo *before);
int jrn_pending(const Journal *journal, const char *id);
StatusCode jrn_rollback(Journal *journal, const char *id, int steps,
                        Registry *reg, int *applied, int *remaining);

int srch_top_colors(const Photo *photo, int limit, ColorRow *rows);
void srch_filter(const Photo *photo, int low, int high, const char *order,
                 int limit, FilterResult *result);
int srch_leaderboard(const Registry *reg, int limit, RankRow *rows);

StatusCode ops_load(Registry *reg, Journal *journal, const Command *cmd);
StatusCode ops_pixel(Registry *reg, Journal *journal, const Command *cmd);
StatusCode ops_generate(Registry *reg, const Command *cmd);
StatusCode ops_filter(Registry *reg, const Command *cmd);
StatusCode ops_inspect(Registry *reg, const Command *cmd);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Command *cmd);
StatusCode ops_leaderboard(Registry *reg, const Command *cmd);

int64_t met_mean_lum(const Photo *photo);
void met_print_palette(const Photo *photo, const ColorRow *rows, int count,
                       const char *mode);
void met_print_filter(const Photo *photo, const FilterResult *result,
                      const char *order);
void met_print_inspect(const Photo *photo);
void met_print_leaderboard(const RankRow *rows, int count);

#endif

