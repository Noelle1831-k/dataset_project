#ifndef NOTEPALETTE_COMMON_H
#define NOTEPALETTE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PALETTES 64
#define MAX_COLORS 32
#define MAX_SNAPSHOTS 96
#define MAX_OPTIONS 10
#define MAX_ID 12
#define MAX_NAME 16
#define MAX_NOTE 20

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP_ID,
    ST_RANGE,
    ST_LIMIT
} StatusCode;

typedef struct {
    char hex[8];
    char role[12];
    char note[24];
    int64_t hue;
    int64_t sat;
    int64_t val;
    int64_t lum;
} Color;

typedef struct {
    char pid[32];
    char name[32];
    char category[16];
    char layout[16];
    Color colors[MAX_COLORS];
    int count;
} Palette;

typedef struct {
    char key[16];
    char value[64];
} Option;

typedef struct {
    Option items[MAX_OPTIONS];
    int count;
} Options;

typedef struct {
    char verb[16];
    Options opts;
} Parsed;

typedef struct {
    Palette items[MAX_PALETTES];
    int count;
} Registry;

typedef struct {
    char pid[32];
    Color *states;
    int *counts;
    int count;
    int capacity;
} JournalChain;

typedef struct {
    JournalChain chains[MAX_PALETTES];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    int64_t count;
    int64_t mean_sat;
    int64_t mean_val;
    int64_t contrast;
    int64_t balance;
} Stats;

typedef struct {
    Palette *palette;
    Stats stats;
} FilterRow;

typedef struct {
    Palette *palette;
    int64_t value;
} RankRow;

extern const char *const DOM_CATEGORIES[5];
extern const char *const DOM_LAYOUTS[3];
extern const char *const DOM_ROLES[3];

int lex_tokenize(const char *line, Parsed *out);
const char *lex_opt(const Options *opts, const char *key);
int lex_parse_uint(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_parse_hex(const char *text, char out[8]);
int lex_parse_enum(const char *text, const char *const allowed[], int count);
int lex_check_keys(const Options *opts, const char *required[], int nr,
                   const char *optional[], int no);
int lex_parse_word(const char *text, size_t maximum, char out[], size_t cap);

void dom_make_color(const char *hex, const char *role, const char *note, Color *out);
void dom_make_palette(const char *pid, const char *name, const char *category,
                      const char *layout, Palette *out);
void dom_copy_colors(Color target[], const Color source[], int count);

void reg_init(Registry *reg);
int reg_add(Registry *reg, const Palette *palette);
Palette *reg_get(Registry *reg, const char *pid);
int reg_has(const Registry *reg, const char *pid);
int reg_count(const Registry *reg);
int64_t reg_total_colors(const Registry *reg);

void jrn_init(Journal *journal);
int jrn_attach(Journal *journal, const char *pid);
int jrn_record(Journal *journal, const char *pid, const Color colors[], int count);
int jrn_depth(Journal *journal, const char *pid);
int jrn_rollback(Journal *journal, const char *pid, int steps, Color out[], int *count);

StatusCode ops_create(OperationEngine *engine, const Options *opts, char out[96]);
StatusCode ops_add(OperationEngine *engine, const Options *opts, char out[96]);
StatusCode ops_update(OperationEngine *engine, const Options *opts, char out[96]);
StatusCode ops_remove(OperationEngine *engine, const Options *opts, char out[96]);
StatusCode ops_reorder(OperationEngine *engine, const Options *opts, char out[96]);
StatusCode ops_rollback(OperationEngine *engine, const Options *opts, char out[96]);

void met_stats(const Palette *palette, Stats *out);
void met_render_detail(const Palette *palette, const Stats *stats, const Color colors[], int count);
void met_render_filter(const char *category, const char *sort_key, int matched,
                       const FilterRow rows[], int shown);
void met_render_rank(const char *metric, int total, const RankRow rows[], int shown);

void srch_sort_colors(Color colors[], int count);
int64_t srch_stat_value(const Palette *palette, const char *sort_key);
int srch_filter(Registry *reg, const char *category, const char *sort_key,
                int limit, FilterRow rows[], int *matched);
int srch_rank(Registry *reg, const char *metric, int limit, RankRow rows[], int *total);

#endif
